package main

import (
	"bytes"
	"context"
	"encoding/json"
	"io"
	"log"
	"log/slog"
	"math"
	"net/http"
	"net/http/httptest"
	"net/url"
	"os"
	"path/filepath"
	"slices"
	"strconv"
	"strings"
	"testing"

	"github.com/testcase-ac/testcase-ac/backend/api/stresser"
	"github.com/testcase-ac/testcase-ac/backend/contracts"
)

func newTestApp(settings Settings, catalog map[[2]string]Problem, client stresser.Client) *App {
	return NewAppWithTypeMetadata(settings, catalog, nil, nil, client)
}

type fakeStresserClient struct {
	t            *testing.T
	wantTarget   contracts.Language
	wantCorrect  contracts.Language
	wantCaseLang contracts.Language
}

func (c *fakeStresserClient) Invoke(_ context.Context, event contracts.StressEvent, _ stresser.ProgressCallback) (contracts.StressResult, error) {
	if event.TargetCodeLang != c.wantTarget {
		c.t.Fatalf("TargetCodeLang = %q, want %q", event.TargetCodeLang, c.wantTarget)
	}
	if event.CorrectCodeLang != c.wantCorrect {
		c.t.Fatalf("CorrectCodeLang = %q, want %q", event.CorrectCodeLang, c.wantCorrect)
	}
	if len(event.CaseProviders) != 1 {
		c.t.Fatalf("len(CaseProviders) = %d, want 1", len(event.CaseProviders))
	}
	if event.CaseProviders[0].Language != c.wantCaseLang {
		c.t.Fatalf("CaseProviders[0].Language = %q, want %q", event.CaseProviders[0].Language, c.wantCaseLang)
	}
	return contracts.StressResult{
		RequestID:         event.RequestID,
		RuntimeSeconds:    2.345,
		Error:             false,
		CorrectCases:      []contracts.CorrectCase{{GeneratedBy: contracts.GeneratedBy{Stage: contracts.CaseProviderSinglegen, ID: "sg-1"}}},
		TotalCases:        1,
		CorrectCasesCount: 1,
	}, nil
}

type okStresserClient struct{}

func (c okStresserClient) Invoke(_ context.Context, event contracts.StressEvent, _ stresser.ProgressCallback) (contracts.StressResult, error) {
	return contracts.StressResult{
		RequestID:         event.RequestID,
		Error:             false,
		TotalCases:        1,
		CorrectCasesCount: 1,
	}, nil
}

type progressStresserClient struct {
	t *testing.T
}

func (c progressStresserClient) Invoke(_ context.Context, event contracts.StressEvent, progress stresser.ProgressCallback) (contracts.StressResult, error) {
	c.t.Helper()
	if !event.StreamProgress || progress == nil {
		c.t.Fatal("streaming request did not enable progress")
	}
	if err := progress(contracts.StressProgress{Stage: contracts.StressProgressStageCompiling, Source: contracts.StressProgressSourceTarget}); err != nil {
		return contracts.StressResult{}, err
	}
	if err := progress(contracts.StressProgress{Stage: contracts.StressProgressStageFinalizing}); err != nil {
		return contracts.StressResult{}, err
	}
	return contracts.StressResult{
		RequestID:         event.RequestID,
		TotalCases:        1,
		CorrectCasesCount: 1,
	}, nil
}

type errorStresserClient struct {
	err error
}

func (c errorStresserClient) Invoke(_ context.Context, _ contracts.StressEvent, _ stresser.ProgressCallback) (contracts.StressResult, error) {
	return contracts.StressResult{}, c.err
}

type progressThenErrorStresserClient struct{}

func (progressThenErrorStresserClient) Invoke(_ context.Context, _ contracts.StressEvent, progress stresser.ProgressCallback) (contracts.StressResult, error) {
	if err := progress(contracts.StressProgress{Stage: contracts.StressProgressStageCompiling, Source: contracts.StressProgressSourceTarget}); err != nil {
		return contracts.StressResult{}, err
	}
	return contracts.StressResult{}, &stresser.InvokeError{
		StatusCode: http.StatusServiceUnavailable,
		Detail:     "Stresser returned an invalid response, try again shortly.",
	}
}

type outputOnlyStresserClient struct {
	t *testing.T
}

func (c outputOnlyStresserClient) Invoke(_ context.Context, event contracts.StressEvent, _ stresser.ProgressCallback) (contracts.StressResult, error) {
	c.t.Helper()
	if event.Iterations != 1 {
		c.t.Fatalf("Iterations = %d, want 1", event.Iterations)
	}
	if len(event.CaseProviders) != 1 {
		c.t.Fatalf("len(CaseProviders) = %d, want 1", len(event.CaseProviders))
	}
	provider := event.CaseProviders[0]
	if provider.Type != contracts.CaseProviderText || provider.ID != contracts.OutputOnlyEmptyInputID || provider.Content != "" {
		c.t.Fatalf("CaseProviders[0] = %#v, want output-only empty text provider", provider)
	}
	return contracts.StressResult{
		RequestID:         event.RequestID,
		Error:             false,
		CorrectCases:      []contracts.CorrectCase{{GeneratedBy: contracts.GeneratedBy{Stage: provider.Type, ID: provider.ID}}},
		TotalCases:        1,
		CorrectCasesCount: 1,
	}, nil
}

func basicStressProblem() Problem {
	return Problem{
		ProblemType:   "boj",
		ExternalID:    "1000",
		TimeLimitMS:   2000,
		MemoryLimitMB: 256,
		CorrectCodes: []CodeFile{
			{Filename: "correct.cpp", Language: "cpp23", Content: "correct"},
		},
		Testcases: []TestcaseFile{
			{Filename: "sample.txt", Content: "1 2\n"},
		},
	}
}

func basicStressRequestBody(t *testing.T) []byte {
	t.Helper()

	iterations := 1
	body, err := json.Marshal(StressRequest{
		TargetCode:     "target",
		TargetCodeLang: "cpp23",
		Iterations:     &iterations,
	})
	if err != nil {
		t.Fatalf("json.Marshal() error = %v", err)
	}
	return body
}

func TestHandleStressStreamsProgressAndFinalResult(t *testing.T) {
	app := newTestApp(
		Settings{RateLimitMax: 100, RateLimitWindowS: 10},
		map[[2]string]Problem{{"boj", "1000"}: basicStressProblem()},
		progressStresserClient{t: t},
	)
	req := httptest.NewRequest(http.MethodPost, "/api/problems/boj/1000/stress", bytes.NewReader(basicStressRequestBody(t)))
	req.Header.Set("Accept", "application/x-ndjson")
	rec := httptest.NewRecorder()

	app.Handler().ServeHTTP(rec, req)

	if rec.Code != http.StatusOK {
		t.Fatalf("status = %d, body = %s", rec.Code, rec.Body.String())
	}
	if got := rec.Header().Get("Content-Type"); got != "application/x-ndjson" {
		t.Fatalf("Content-Type = %q", got)
	}
	if got := strings.Join(rec.Header().Values("Vary"), ","); !strings.Contains(got, "Accept") {
		t.Fatalf("Vary = %q, want Accept", got)
	}

	decoder := json.NewDecoder(rec.Body)
	var records []struct {
		Type     string                    `json:"type"`
		Progress *contracts.StressProgress `json:"progress"`
		Result   *StressResponse           `json:"result"`
	}
	for decoder.More() {
		var record struct {
			Type     string                    `json:"type"`
			Progress *contracts.StressProgress `json:"progress"`
			Result   *StressResponse           `json:"result"`
		}
		if err := decoder.Decode(&record); err != nil {
			t.Fatalf("Decode() error = %v", err)
		}
		records = append(records, record)
	}
	if len(records) != 3 {
		t.Fatalf("records = %#v, want two progress records and one result", records)
	}
	if records[0].Type != "progress" || records[0].Progress == nil || records[0].Progress.Source != contracts.StressProgressSourceTarget {
		t.Fatalf("first record = %#v", records[0])
	}
	if records[1].Type != "progress" || records[1].Progress == nil || records[1].Progress.Stage != contracts.StressProgressStageFinalizing {
		t.Fatalf("second record = %#v", records[1])
	}
	if records[2].Type != "result" || records[2].Result == nil || records[2].Result.CorrectCasesCount != 1 {
		t.Fatalf("final record = %#v", records[2])
	}
}

func TestHandleStressStreamKeepsErrorJSONBeforeProgressStarts(t *testing.T) {
	app := newTestApp(
		Settings{RateLimitMax: 100, RateLimitWindowS: 10},
		map[[2]string]Problem{{"boj", "1000"}: basicStressProblem()},
		errorStresserClient{err: &stresser.InvokeError{
			StatusCode: http.StatusServiceUnavailable,
			Detail:     "Stresser is unavailable, try again shortly.",
		}},
	)
	req := httptest.NewRequest(http.MethodPost, "/api/problems/boj/1000/stress", bytes.NewReader(basicStressRequestBody(t)))
	req.Header.Set("Accept", stressStreamContentType)
	rec := httptest.NewRecorder()

	app.Handler().ServeHTTP(rec, req)

	if rec.Code != http.StatusServiceUnavailable {
		t.Fatalf("status = %d, body = %s", rec.Code, rec.Body.String())
	}
	if got := rec.Header().Get("Content-Type"); got != "application/json" {
		t.Fatalf("Content-Type = %q, want application/json", got)
	}
	var response errorResponse
	if err := json.Unmarshal(rec.Body.Bytes(), &response); err != nil {
		t.Fatalf("json.Unmarshal() error = %v", err)
	}
	if response.Detail != "Stresser is unavailable, try again shortly." {
		t.Fatalf("response.Detail = %q", response.Detail)
	}
}

func TestHandleStressStreamEndsWithoutFalseResultAfterProgressFailure(t *testing.T) {
	app := newTestApp(
		Settings{RateLimitMax: 100, RateLimitWindowS: 10},
		map[[2]string]Problem{{"boj", "1000"}: basicStressProblem()},
		progressThenErrorStresserClient{},
	)
	req := httptest.NewRequest(http.MethodPost, "/api/problems/boj/1000/stress", bytes.NewReader(basicStressRequestBody(t)))
	req.Header.Set("Accept", stressStreamContentType)
	rec := httptest.NewRecorder()

	app.Handler().ServeHTTP(rec, req)

	if rec.Code != http.StatusOK {
		t.Fatalf("status = %d, body = %s", rec.Code, rec.Body.String())
	}
	var record stressHTTPStreamRecord
	decoder := json.NewDecoder(rec.Body)
	if err := decoder.Decode(&record); err != nil {
		t.Fatalf("Decode(progress) error = %v", err)
	}
	if record.Type != "progress" || record.Progress == nil {
		t.Fatalf("record = %#v", record)
	}
	if err := decoder.Decode(&record); err != io.EOF {
		t.Fatalf("Decode(after progress) error = %v, want EOF", err)
	}
}

func TestHandleStressOutputOnlyRunsEmptyStdin(t *testing.T) {
	problem := Problem{
		ProblemType:   "boj",
		ExternalID:    "2557",
		TimeLimitMS:   2000,
		MemoryLimitMB: 256,
		OutputOnly:    true,
		CorrectCodes: []CodeFile{
			{Filename: "correct.cpp", Language: contracts.LanguageCpp23, Content: "correct"},
		},
	}
	iterations := 25
	body, err := json.Marshal(StressRequest{
		TargetCode:         "target",
		TargetCodeLang:     contracts.LanguageCpp23,
		GeneratorFilenames: []string{},
		SinglegenFilenames: []string{},
		TestcaseFilenames:  []string{},
		Iterations:         &iterations,
	})
	if err != nil {
		t.Fatalf("json.Marshal() error = %v", err)
	}
	app := newTestApp(
		Settings{RateLimitMax: 100, RateLimitWindowS: 10},
		map[[2]string]Problem{{"boj", "2557"}: problem},
		outputOnlyStresserClient{t: t},
	)

	req := httptest.NewRequest(http.MethodPost, "/api/problems/boj/2557/stress", bytes.NewReader(body))
	rec := httptest.NewRecorder()
	app.Handler().ServeHTTP(rec, req)

	if rec.Code != http.StatusOK {
		t.Fatalf("status = %d, body = %s", rec.Code, rec.Body.String())
	}
	var response StressResponse
	if err := json.Unmarshal(rec.Body.Bytes(), &response); err != nil {
		t.Fatalf("json.Unmarshal() error = %v", err)
	}
	if response.CorrectCasesCount != 1 || len(response.AttemptedCases) != 1 {
		t.Fatalf("response = %+v, want one attempted output-only case", response)
	}
	if response.AttemptedCases[0].ID != contracts.OutputOnlyEmptyInputID {
		t.Fatalf("AttemptedCases[0].ID = %q, want %q", response.AttemptedCases[0].ID, contracts.OutputOnlyEmptyInputID)
	}
}

func TestHandleStressAcceptsSupportedTargetLanguages(t *testing.T) {
	for _, lang := range contracts.SupportedLanguageList {
		t.Run(string(lang), func(t *testing.T) {
			problem := Problem{
				ProblemType:   "boj",
				ExternalID:    "1000",
				TimeLimitMS:   2000,
				MemoryLimitMB: 256,
				CorrectCodes: []CodeFile{
					{Filename: "correct.any", Language: lang, Content: "correct"},
				},
				Singlegens: []CodeFile{
					{Filename: "singlegen.any", Language: lang, Content: "generator"},
				},
			}
			app := newTestApp(
				Settings{RateLimitMax: 100, RateLimitWindowS: 10},
				map[[2]string]Problem{{"boj", "1000"}: problem},
				&fakeStresserClient{t: t, wantTarget: lang, wantCorrect: lang, wantCaseLang: lang},
			)

			iterations := 1
			body, err := json.Marshal(StressRequest{
				TargetCode:     "target",
				TargetCodeLang: lang,
				Iterations:     &iterations,
			})
			if err != nil {
				t.Fatalf("json.Marshal() error = %v", err)
			}

			req := httptest.NewRequest(http.MethodPost, "/api/problems/boj/1000/stress", bytes.NewReader(body))
			rec := httptest.NewRecorder()
			app.Handler().ServeHTTP(rec, req)

			if rec.Code != http.StatusOK {
				t.Fatalf("status = %d, body = %s", rec.Code, rec.Body.String())
			}

			var response StressResponse
			if err := json.Unmarshal(rec.Body.Bytes(), &response); err != nil {
				t.Fatalf("json.Unmarshal() error = %v", err)
			}
			if response.Status != "not_found" {
				t.Fatalf("response.Status = %q, want %q", response.Status, "not_found")
			}
			if response.CorrectCasesCount != 1 {
				t.Fatalf("response.CorrectCasesCount = %d, want 1", response.CorrectCasesCount)
			}
			if response.RuntimeSeconds != 2.345 {
				t.Fatalf("response.RuntimeSeconds = %v, want 2.345", response.RuntimeSeconds)
			}
		})
	}
}

func TestHandleStressRejectsOversizedTargetCode(t *testing.T) {
	app := newTestApp(
		Settings{RateLimitMax: 100, RateLimitWindowS: 10},
		map[[2]string]Problem{{"boj", "1000"}: basicStressProblem()},
		okStresserClient{},
	)
	body, err := json.Marshal(StressRequest{
		TargetCode:     strings.Repeat("x", contracts.MaxSubmittedCodeBytes+1),
		TargetCodeLang: contracts.LanguageCpp23,
	})
	if err != nil {
		t.Fatalf("json.Marshal() error = %v", err)
	}

	req := httptest.NewRequest(http.MethodPost, "/api/problems/boj/1000/stress", bytes.NewReader(body))
	rec := httptest.NewRecorder()
	app.Handler().ServeHTTP(rec, req)

	if rec.Code != http.StatusUnprocessableEntity {
		t.Fatalf("status = %d, body = %s", rec.Code, rec.Body.String())
	}
	if !strings.Contains(rec.Body.String(), "targetCode must be at most 524288 bytes") {
		t.Fatalf("body = %s, want targetCode size limit error", rec.Body.String())
	}
}

func TestHandleStressReportsClientClosedWhenRequestContextCanceled(t *testing.T) {
	// Given: a valid stress request whose stresser invoke returns context.Canceled.
	problem := basicStressProblem()
	body := basicStressRequestBody(t)
	app := newTestApp(
		Settings{RateLimitMax: 100, RateLimitWindowS: 10},
		map[[2]string]Problem{{"boj", "1000"}: problem},
		errorStresserClient{err: context.Canceled},
	)
	req := httptest.NewRequest(http.MethodPost, "/api/problems/boj/1000/stress", bytes.NewReader(body))
	rec := httptest.NewRecorder()

	// When: the stress handler receives the cancellation from the stresser client.
	app.Handler().ServeHTTP(rec, req)

	// Then: the API reports client-closed request instead of stresser unavailable.
	if rec.Code != statusClientClosedRequest {
		t.Fatalf("status = %d, want %d; body = %s", rec.Code, statusClientClosedRequest, rec.Body.String())
	}

	var response errorResponse
	if err := json.Unmarshal(rec.Body.Bytes(), &response); err != nil {
		t.Fatalf("json.Unmarshal() error = %v", err)
	}
	if response.Detail != clientClosedRequestDetail {
		t.Fatalf("response.Detail = %q, want %q", response.Detail, clientClosedRequestDetail)
	}
}

func TestHandleStressKeepsStresserInvokeErrorWhenRequestContextActive(t *testing.T) {
	problem := basicStressProblem()
	app := newTestApp(
		Settings{RateLimitMax: 100, RateLimitWindowS: 10},
		map[[2]string]Problem{{"boj", "1000"}: problem},
		errorStresserClient{err: &stresser.InvokeError{
			StatusCode: http.StatusServiceUnavailable,
			Detail:     "Stresser is unavailable, try again shortly.",
		}},
	)
	body := basicStressRequestBody(t)

	req := httptest.NewRequest(http.MethodPost, "/api/problems/boj/1000/stress", bytes.NewReader(body))
	rec := httptest.NewRecorder()
	app.Handler().ServeHTTP(rec, req)

	if rec.Code != http.StatusServiceUnavailable {
		t.Fatalf("status = %d, want %d; body = %s", rec.Code, http.StatusServiceUnavailable, rec.Body.String())
	}

	var response errorResponse
	if err := json.Unmarshal(rec.Body.Bytes(), &response); err != nil {
		t.Fatalf("json.Unmarshal() error = %v", err)
	}
	if response.Detail != "Stresser is unavailable, try again shortly." {
		t.Fatalf("response.Detail = %q, want stresser unavailable detail", response.Detail)
	}
}

func TestRateLimitUsesXForwardedFor(t *testing.T) {
	problem := Problem{
		ProblemType:   "boj",
		ExternalID:    "1000",
		TimeLimitMS:   2000,
		MemoryLimitMB: 256,
		CorrectCodes: []CodeFile{
			{Filename: "correct.cpp", Language: "cpp23", Content: "correct"},
		},
		Testcases: []TestcaseFile{
			{Filename: "sample.txt", Content: "1 2\n"},
		},
	}
	app := newTestApp(
		Settings{RateLimitMax: 1, RateLimitWindowS: 60},
		map[[2]string]Problem{{"boj", "1000"}: problem},
		okStresserClient{},
	)
	iterations := 1
	body, err := json.Marshal(StressRequest{
		TargetCode:     "target",
		TargetCodeLang: "cpp23",
		Iterations:     &iterations,
	})
	if err != nil {
		t.Fatalf("json.Marshal() error = %v", err)
	}

	first := httptest.NewRequest(http.MethodPost, "/api/problems/boj/1000/stress", bytes.NewReader(body))
	first.RemoteAddr = "127.0.0.1:10000"
	first.Header.Set("X-Forwarded-For", "203.0.113.10")
	firstRec := httptest.NewRecorder()
	app.Handler().ServeHTTP(firstRec, first)
	if firstRec.Code != http.StatusOK {
		t.Fatalf("first status = %d, body = %s", firstRec.Code, firstRec.Body.String())
	}

	second := httptest.NewRequest(http.MethodPost, "/api/problems/boj/1000/stress", bytes.NewReader(body))
	second.RemoteAddr = "127.0.0.1:10001"
	second.Header.Set("X-Forwarded-For", "203.0.113.10")
	secondRec := httptest.NewRecorder()
	app.Handler().ServeHTTP(secondRec, second)
	if secondRec.Code != http.StatusTooManyRequests {
		t.Fatalf("second status = %d, want %d; body = %s", secondRec.Code, http.StatusTooManyRequests, secondRec.Body.String())
	}

	third := httptest.NewRequest(http.MethodPost, "/api/problems/boj/1000/stress", bytes.NewReader(body))
	third.RemoteAddr = "127.0.0.1:10002"
	third.Header.Set("X-Forwarded-For", "203.0.113.11")
	thirdRec := httptest.NewRecorder()
	app.Handler().ServeHTTP(thirdRec, third)
	if thirdRec.Code != http.StatusOK {
		t.Fatalf("third status = %d, body = %s", thirdRec.Code, thirdRec.Body.String())
	}
}

func TestGetProblemAcceptsEscapedSlashExternalID(t *testing.T) {
	problem := Problem{
		ProblemType:   "koi",
		ExternalID:    "2020/1/elem/1",
		Title:         "박 터뜨리기",
		TimeLimitMS:   2000,
		MemoryLimitMB: 256,
		OutputOnly:    true,
	}
	app := newTestApp(
		Settings{RateLimitMax: 1, RateLimitWindowS: 60},
		map[[2]string]Problem{{"koi", "2020/1/elem/1"}: problem},
		okStresserClient{},
	)

	req := httptest.NewRequest(http.MethodGet, "/api/problems/koi/2020%2F1%2Felem%2F1", nil)
	rec := httptest.NewRecorder()
	app.Handler().ServeHTTP(rec, req)

	if rec.Code != http.StatusOK {
		t.Fatalf("status = %d, body = %s", rec.Code, rec.Body.String())
	}
	var response ProblemDetail
	if err := json.Unmarshal(rec.Body.Bytes(), &response); err != nil {
		t.Fatalf("json.Unmarshal() error = %v", err)
	}
	if response.ExternalID != "2020/1/elem/1" {
		t.Fatalf("ExternalID = %q, want nested id", response.ExternalID)
	}
	if !response.OutputOnly {
		t.Fatal("OutputOnly = false, want true")
	}
}

func TestListProblemsIncludesTypeMetadataWhenFiltered(t *testing.T) {
	problem := Problem{
		ProblemType:   "koi",
		ExternalID:    "2025/1/elem/1",
		Title:         "Test",
		TimeLimitMS:   2000,
		MemoryLimitMB: 256,
		CorrectCodes:  []CodeFile{{Filename: "correct.cpp", Language: contracts.LanguageCpp23}},
		Generators:    []CodeFile{{Filename: "generator.cpp", Language: contracts.LanguageCpp23}},
		Runnable:      true,
	}
	app := NewAppWithTypeMetadata(
		Settings{RateLimitMax: 1, RateLimitWindowS: 60},
		map[[2]string]Problem{{"koi", "2025/1/elem/1"}: problem},
		map[string]TypeMetadata{
			"koi": {
				Label: "KOI",
				Segments: []TypeMetadataSegment{
					{Label: "{}년"},
					{Label: "{}차대회"},
					{Labels: []TypeMetadataSegmentLabel{
						{Value: "elem", Label: "초등부"},
						{Value: "mid", Label: "중등부"},
						{Value: "high", Label: "고등부"},
					}},
					{Label: "{}번"},
				},
			},
		},
		nil,
		okStresserClient{},
	)

	req := httptest.NewRequest(http.MethodGet, "/api/problems?problemType=koi", nil)
	rec := httptest.NewRecorder()
	app.Handler().ServeHTTP(rec, req)

	if rec.Code != http.StatusOK {
		t.Fatalf("status = %d, body = %s", rec.Code, rec.Body.String())
	}
	var response ProblemList
	if err := json.Unmarshal(rec.Body.Bytes(), &response); err != nil {
		t.Fatalf("json.Unmarshal() error = %v", err)
	}
	if response.TypeMetadata == nil {
		t.Fatal("TypeMetadata = nil, want metadata")
	}
	labels := response.TypeMetadata.Segments[2].Labels
	if len(labels) != 3 || labels[0].Value != "elem" || labels[1].Value != "mid" || labels[2].Value != "high" {
		t.Fatalf("labels = %#v, want elem/mid/high order", labels)
	}
	if len(response.ProblemTypes) != 1 {
		t.Fatalf("ProblemTypes = %#v, want one type", response.ProblemTypes)
	}
	if response.ProblemTypes[0].ProblemType != "koi" || response.ProblemTypes[0].Label == nil || *response.ProblemTypes[0].Label != "KOI" || response.ProblemTypes[0].Total != 1 || response.ProblemTypes[0].Runnable != 1 {
		t.Fatalf("ProblemTypes[0] = %#v, want KOI summary", response.ProblemTypes[0])
	}
	if len(response.Problems) != 1 || !response.Problems[0].Runnable || !response.Problems[0].HasGenerator {
		t.Fatalf("Problems = %#v, want runnable problem summary with generator", response.Problems)
	}
}

func TestListProblemsReportsGeneratorAndOutputOnlyStatus(t *testing.T) {
	problem := Problem{
		ProblemType:  "koi",
		ExternalID:   "2026/1/elem/1",
		CorrectCodes: []CodeFile{{Filename: "correct.cpp", Language: contracts.LanguageCpp23}},
		Testcases:    []TestcaseFile{{Filename: "sample_1.in"}},
		Runnable:     true,
	}
	outputOnlyProblem := Problem{
		ProblemType: "koi",
		ExternalID:  "2026/1/elem/2",
		OutputOnly:  true,
		Runnable:    true,
	}
	app := newTestApp(
		Settings{RateLimitMax: 1, RateLimitWindowS: 60},
		map[[2]string]Problem{
			{"koi", problem.ExternalID}:           problem,
			{"koi", outputOnlyProblem.ExternalID}: outputOnlyProblem,
		},
		okStresserClient{},
	)

	req := httptest.NewRequest(http.MethodGet, "/api/problems?problemType=koi", nil)
	rec := httptest.NewRecorder()
	app.Handler().ServeHTTP(rec, req)

	var response ProblemList
	if err := json.Unmarshal(rec.Body.Bytes(), &response); err != nil {
		t.Fatalf("json.Unmarshal() error = %v", err)
	}
	if len(response.Problems) != 2 || response.Problems[0].HasGenerator || response.Problems[0].OutputOnly || !response.Problems[1].OutputOnly {
		t.Fatalf("Problems = %#v, want generator and output-only status in summaries", response.Problems)
	}
}

func TestListProblemsSortsFiltersAndPaginates(t *testing.T) {
	app := newTestApp(
		Settings{RateLimitMax: 100, RateLimitWindowS: 60},
		map[[2]string]Problem{
			{"boj", "10"}:  {ProblemType: "boj", ExternalID: "10", Title: "Ten", Runnable: true},
			{"boj", "2"}:   {ProblemType: "boj", ExternalID: "2", Title: "Two", Runnable: false},
			{"koi", "100"}: {ProblemType: "koi", ExternalID: "100", Title: "Ten Alpha", Runnable: true},
		},
		okStresserClient{},
	)
	fetch := func(targetApp *App, target string) ProblemList {
		t.Helper()
		req := httptest.NewRequest(http.MethodGet, target, nil)
		rec := httptest.NewRecorder()
		targetApp.Handler().ServeHTTP(rec, req)
		if rec.Code != http.StatusOK {
			t.Fatalf("GET %s status = %d, body = %s", target, rec.Code, rec.Body.String())
		}
		var out ProblemList
		if err := json.Unmarshal(rec.Body.Bytes(), &out); err != nil {
			t.Fatalf("json.Unmarshal(%s) error = %v", target, err)
		}
		return out
	}

	page1 := fetch(app, "/api/problems?limit=2")
	if page1.Total != 3 || len(page1.Problems) != 2 || page1.Problems[0].ExternalID != "2" || page1.Problems[1].ExternalID != "10" {
		t.Fatalf("page1 = %#v, want boj/2 then boj/10 of total 3", page1)
	}
	if page1.NextCursor == nil || *page1.NextCursor != "2" {
		t.Fatalf("page1.NextCursor = %v, want %q", page1.NextCursor, "2")
	}

	page2 := fetch(app, "/api/problems?limit=2&cursor="+*page1.NextCursor)
	if page2.Total != 3 || len(page2.Problems) != 1 || page2.Problems[0].ProblemType != "koi" || page2.NextCursor != nil {
		t.Fatalf("page2 = %#v, want final koi/100 with nil NextCursor", page2)
	}

	filtered := fetch(app, "/api/problems?problemType=boj&q=TEN")
	if filtered.Total != 1 || len(filtered.Problems) != 1 || filtered.Problems[0].ExternalID != "10" || filtered.NextCursor != nil {
		t.Fatalf("filtered = %#v, want boj/10 only", filtered)
	}

	pastEnd := fetch(app, "/api/problems?limit=2&cursor="+strconv.Itoa(math.MaxInt))
	if pastEnd.Total != 3 || pastEnd.Problems == nil || len(pastEnd.Problems) != 0 || pastEnd.NextCursor != nil {
		t.Fatalf("pastEnd = %#v, want non-nil empty slice and nil NextCursor", pastEnd)
	}

	emptyApp := newTestApp(Settings{RateLimitMax: 10, RateLimitWindowS: 60}, nil, okStresserClient{})
	empty := fetch(emptyApp, "/api/problems")
	if empty.Problems == nil || len(empty.Problems) != 0 || empty.ProblemTypes == nil || len(empty.ProblemTypes) != 0 {
		t.Fatalf("empty = %#v, want non-nil empty slices", empty)
	}
}

func TestValidationDetailListsSupportedTargetLanguages(t *testing.T) {
	want := "targetCodeLang must be one of cpp23, cpp20, cpp17, cpp14, c11, c99, python3, java, nodejs, pypy3, golang, kotlin, rust2021, csharp"
	if got := supportedTargetCodeLangDetail; got != want {
		t.Fatalf("supportedTargetCodeLangDetail = %q, want %q", got, want)
	}
	for _, language := range contracts.SupportedLanguageList {
		if !strings.Contains(supportedTargetCodeLangDetail, string(language)) {
			t.Fatalf("supportedTargetCodeLangDetail missing language %q", language)
		}
	}
}

type inlineMaterialsStresserClient struct {
	t *testing.T
}

func (c *inlineMaterialsStresserClient) Invoke(_ context.Context, event contracts.StressEvent, _ stresser.ProgressCallback) (contracts.StressResult, error) {
	if event.CorrectCode != "inline-correct" {
		c.t.Fatalf("CorrectCode = %q, want inline-correct", event.CorrectCode)
	}
	if event.CorrectCodeLang != "python3" {
		c.t.Fatalf("CorrectCodeLang = %q, want python3", event.CorrectCodeLang)
	}
	if event.CheckerCode != "" {
		c.t.Fatalf("CheckerCode = %q, want empty override", event.CheckerCode)
	}
	if len(event.CaseProviders) != 2 {
		c.t.Fatalf("len(CaseProviders) = %d, want 2", len(event.CaseProviders))
	}
	if event.CaseProviders[0].Type != contracts.CaseProviderText || event.CaseProviders[1].Type != contracts.CaseProviderGenerator {
		c.t.Fatalf("CaseProviders = %#v, want inline text + generator", event.CaseProviders)
	}
	return contracts.StressResult{
		RequestID:         event.RequestID,
		RuntimeSeconds:    1.234,
		Error:             false,
		CorrectCases:      []contracts.CorrectCase{{GeneratedBy: contracts.GeneratedBy{Stage: contracts.CaseProviderGenerator, ID: "generator_inline.py", Seed: new("7")}}},
		TotalCases:        1,
		CorrectCasesCount: 1,
	}, nil
}

func TestHandleStressAcceptsInlineCustomMaterials(t *testing.T) {
	problem := Problem{
		ProblemType:   "boj",
		ExternalID:    "1000",
		TimeLimitMS:   2000,
		MemoryLimitMB: 256,
		CorrectCodes: []CodeFile{
			{Filename: "correct.cpp", Language: "cpp23", Content: "repo-correct"},
		},
		Checker: &CodeFile{Filename: "checker.cpp", Language: "cpp23", Content: "repo-checker"},
	}
	app := newTestApp(
		Settings{RateLimitMax: 100, RateLimitWindowS: 10},
		map[[2]string]Problem{{"boj", "1000"}: problem},
		&inlineMaterialsStresserClient{t: t},
	)

	body, err := json.Marshal(StressRequest{
		TargetCode:         "target",
		TargetCodeLang:     "cpp23",
		CorrectCode:        "inline-correct",
		CorrectCodeLang:    "python3",
		CheckerCode:        new(""),
		GeneratorSources:   []InlineCodeInput{{ID: "generator_inline.py", Code: "print(0)", Language: "python3"}},
		TextTestcases:      []InlineTextcaseInput{{ID: "sample.txt", Content: "1 2\n"}},
		GeneratorFilenames: []string{},
		SinglegenFilenames: []string{},
		TestcaseFilenames:  []string{},
	})
	if err != nil {
		t.Fatalf("json.Marshal() error = %v", err)
	}

	req := httptest.NewRequest(http.MethodPost, "/api/problems/boj/1000/stress", bytes.NewReader(body))
	rec := httptest.NewRecorder()
	app.Handler().ServeHTTP(rec, req)

	if rec.Code != http.StatusOK {
		t.Fatalf("status = %d, body = %s", rec.Code, rec.Body.String())
	}
}

type customInvocationStresserClient struct {
	t *testing.T
}

func (c *customInvocationStresserClient) Invoke(_ context.Context, event contracts.StressEvent, _ stresser.ProgressCallback) (contracts.StressResult, error) {
	if event.TargetTimeLimit != 2.5 {
		c.t.Fatalf("TargetTimeLimit = %.3f, want 2.5", event.TargetTimeLimit)
	}
	if event.TargetMemoryLimit != 384 {
		c.t.Fatalf("TargetMemoryLimit = %d, want 384", event.TargetMemoryLimit)
	}
	if event.CorrectTimeLimit != 2.5 {
		c.t.Fatalf("CorrectTimeLimit = %.3f, want 2.5", event.CorrectTimeLimit)
	}
	if event.CorrectMemoryLimit != 384 {
		c.t.Fatalf("CorrectMemoryLimit = %d, want 384", event.CorrectMemoryLimit)
	}
	return contracts.StressResult{
		RequestID:         event.RequestID,
		RuntimeSeconds:    1.234,
		Error:             false,
		CorrectCases:      []contracts.CorrectCase{{GeneratedBy: contracts.GeneratedBy{Stage: contracts.CaseProviderGenerator, ID: "generator_inline.py", Seed: new("7")}}},
		TotalCases:        1,
		CorrectCasesCount: 1,
	}, nil
}

func TestHandleCustomStressAcceptsExplicitLimits(t *testing.T) {
	app := newTestApp(
		Settings{RateLimitMax: 100, RateLimitWindowS: 10},
		map[[2]string]Problem{},
		&customInvocationStresserClient{t: t},
	)

	timeLimitMS := 2500
	memoryLimitMB := 384
	body, err := json.Marshal(StressRequest{
		TargetCode:      "target",
		TargetCodeLang:  "cpp23",
		TimeLimitMS:     &timeLimitMS,
		MemoryLimitMB:   &memoryLimitMB,
		CorrectCode:     "inline-correct",
		CorrectCodeLang: "python3",
		CheckerCode:     new(""),
		GeneratorSources: []InlineCodeInput{
			{ID: "generator_inline.py", Code: "print(0)", Language: "python3"},
		},
		TextTestcases: []InlineTextcaseInput{
			{ID: "sample.txt", Content: "1 2\n"},
		},
	})
	if err != nil {
		t.Fatalf("json.Marshal() error = %v", err)
	}

	req := httptest.NewRequest(http.MethodPost, "/api/custom-invocation/stress", bytes.NewReader(body))
	rec := httptest.NewRecorder()
	app.Handler().ServeHTTP(rec, req)

	if rec.Code != http.StatusOK {
		t.Fatalf("status = %d, body = %s", rec.Code, rec.Body.String())
	}
}

func TestHandleCustomStressRejectsOversizedLimits(t *testing.T) {
	app := newTestApp(
		Settings{RateLimitMax: 100, RateLimitWindowS: 10},
		map[[2]string]Problem{},
		&customInvocationStresserClient{t: t},
	)

	timeLimitMS := maxCustomTimeLimitMS + 1
	memoryLimitMB := maxCustomMemoryLimitMB + 1
	body, err := json.Marshal(StressRequest{
		TargetCode:      "target",
		TargetCodeLang:  "cpp23",
		TimeLimitMS:     &timeLimitMS,
		MemoryLimitMB:   &memoryLimitMB,
		CorrectCode:     "inline-correct",
		CorrectCodeLang: "cpp23",
		TextTestcases:   []InlineTextcaseInput{{ID: "sample.txt", Content: "1 2\n"}},
	})
	if err != nil {
		t.Fatalf("json.Marshal() error = %v", err)
	}

	req := httptest.NewRequest(http.MethodPost, "/api/custom-invocation/stress", bytes.NewReader(body))
	rec := httptest.NewRecorder()
	app.Handler().ServeHTTP(rec, req)

	if rec.Code != http.StatusUnprocessableEntity {
		t.Fatalf("status = %d, body = %s", rec.Code, rec.Body.String())
	}
	if !strings.Contains(rec.Body.String(), "timeLimitMs must be between 1 and 10000") {
		t.Fatalf("body = %s, want timeLimitMs range error", rec.Body.String())
	}
}

func TestHandleCustomStressRejectsOversizedTotalRuntimeLimit(t *testing.T) {
	app := newTestApp(
		Settings{RateLimitMax: 100, RateLimitWindowS: 10},
		map[[2]string]Problem{},
		&customInvocationStresserClient{t: t},
	)

	timeLimitMS := 2500
	memoryLimitMB := 384
	totalRuntimeLimitSeconds := contracts.MaxTotalRuntimeLimitSeconds + 1
	body, err := json.Marshal(StressRequest{
		TargetCode:               "target",
		TargetCodeLang:           "cpp23",
		TimeLimitMS:              &timeLimitMS,
		MemoryLimitMB:            &memoryLimitMB,
		TotalRuntimeLimitSeconds: &totalRuntimeLimitSeconds,
		CorrectCode:              "inline-correct",
		CorrectCodeLang:          "cpp23",
		TextTestcases:            []InlineTextcaseInput{{ID: "sample.txt", Content: "1 2\n"}},
	})
	if err != nil {
		t.Fatalf("json.Marshal() error = %v", err)
	}

	req := httptest.NewRequest(http.MethodPost, "/api/custom-invocation/stress", bytes.NewReader(body))
	rec := httptest.NewRecorder()
	app.Handler().ServeHTTP(rec, req)

	if rec.Code != http.StatusUnprocessableEntity {
		t.Fatalf("status = %d, body = %s", rec.Code, rec.Body.String())
	}
	if !strings.Contains(rec.Body.String(), "totalRuntimeLimitSeconds must be between 1 and 90") {
		t.Fatalf("body = %s, want totalRuntimeLimitSeconds range error", rec.Body.String())
	}
}

func TestHandleCustomStressRejectsOversizedBody(t *testing.T) {
	app := newTestApp(
		Settings{RateLimitMax: 100, RateLimitWindowS: 10},
		map[[2]string]Problem{},
		&customInvocationStresserClient{t: t},
	)

	body := strings.NewReader(`{"targetCode":"` + strings.Repeat("x", maxStressRequestBodyBytes) + `"}`)
	req := httptest.NewRequest(http.MethodPost, "/api/custom-invocation/stress", body)
	rec := httptest.NewRecorder()
	app.Handler().ServeHTTP(rec, req)

	if rec.Code != http.StatusRequestEntityTooLarge {
		t.Fatalf("status = %d, body = %s", rec.Code, rec.Body.String())
	}
	if !strings.Contains(rec.Body.String(), maxStressRequestBodyBytesMsg) {
		t.Fatalf("body = %s, want request body limit error", rec.Body.String())
	}
}

// captureJSONLogs replaces the process-global default logger; callers must not use t.Parallel().
func captureJSONLogs(t *testing.T) *bytes.Buffer {
	t.Helper()
	var output bytes.Buffer
	originalLogger := slog.Default()
	originalWriter := log.Writer()
	originalFlags := log.Flags()
	slog.SetDefault(slog.New(slog.NewJSONHandler(&output, nil)))
	t.Cleanup(func() {
		slog.SetDefault(originalLogger)
		log.SetOutput(originalWriter)
		log.SetFlags(originalFlags)
	})
	return &output
}

func parseSearchLogEvents(t *testing.T, buf *bytes.Buffer) []map[string]any {
	t.Helper()
	var events []map[string]any
	for line := range strings.SplitSeq(strings.TrimSpace(buf.String()), "\n") {
		if line == "" {
			continue
		}
		var record map[string]any
		if err := json.Unmarshal([]byte(line), &record); err != nil {
			t.Fatalf("json.Unmarshal(%q) error = %v", line, err)
		}
		if record["msg"] == "problem_search" {
			events = append(events, record)
		}
	}
	return events
}

func TestListProblemsLogsSearchQueriesAndResultCounts(t *testing.T) {
	app := newTestApp(
		Settings{RateLimitMax: 100, RateLimitWindowS: 10},
		map[[2]string]Problem{
			{"boj", "1000"}:  {ProblemType: "boj", ExternalID: "1000", Title: "A+B", Runnable: true},
			{"boj", "10000"}: {ProblemType: "boj", ExternalID: "10000", Title: "원 영역", Runnable: false},
			{"boj", "12865"}: {ProblemType: "boj", ExternalID: "12865", Title: "평범한 배낭", Runnable: false},
		},
		okStresserClient{},
	)

	t.Run("logs empty result searches with normalized query and request id", func(t *testing.T) {
		logs := captureJSONLogs(t)
		req := httptest.NewRequest(http.MethodGet, "/api/problems?q=%20BOJ%2010845%20&limit=50", nil)
		rec := httptest.NewRecorder()
		app.Handler().ServeHTTP(rec, req)

		if rec.Code != http.StatusOK {
			t.Fatalf("status = %d, want 200", rec.Code)
		}
		events := parseSearchLogEvents(t, logs)
		if len(events) != 1 {
			t.Fatalf("problem_search events = %d, want 1 (%v)", len(events), events)
		}
		event := events[0]
		if event["request_id"] != rec.Header().Get(requestIDHeader) {
			t.Fatalf("request_id = %v, want %q", event["request_id"], rec.Header().Get(requestIDHeader))
		}
		if event["query"] != "boj 10845" {
			t.Fatalf("query = %v, want %q", event["query"], "boj 10845")
		}
		if event["total"] != float64(0) || event["runnable_total"] != float64(0) {
			t.Fatalf("counts = (total=%v, runnable_total=%v), want (0, 0)", event["total"], event["runnable_total"])
		}
		if _, exists := event["query_truncated"]; exists {
			t.Fatalf("unexpected query_truncated field in %v", event)
		}
		if _, exists := event["problem_type"]; exists {
			t.Fatalf("unexpected problem_type field in %v", event)
		}
	})

	t.Run("logs total and runnable_total across all matches even with small limit", func(t *testing.T) {
		logs := captureJSONLogs(t)
		req := httptest.NewRequest(http.MethodGet, "/api/problems?q=1000&problemType=boj&limit=1", nil)
		rec := httptest.NewRecorder()
		app.Handler().ServeHTTP(rec, req)

		events := parseSearchLogEvents(t, logs)
		if len(events) != 1 {
			t.Fatalf("problem_search events = %d, want 1", len(events))
		}
		event := events[0]
		if event["total"] != float64(2) || event["runnable_total"] != float64(1) {
			t.Fatalf("counts = (total=%v, runnable_total=%v), want (2, 1)", event["total"], event["runnable_total"])
		}
		if event["problem_type"] != "boj" {
			t.Fatalf("problem_type = %v, want %q", event["problem_type"], "boj")
		}
	})

	t.Run("logs non-runnable-only matches with total > 0 and runnable_total == 0", func(t *testing.T) {
		logs := captureJSONLogs(t)
		req := httptest.NewRequest(http.MethodGet, "/api/problems?q=12865", nil)
		rec := httptest.NewRecorder()
		app.Handler().ServeHTTP(rec, req)

		events := parseSearchLogEvents(t, logs)
		if len(events) != 1 {
			t.Fatalf("problem_search events = %d, want 1", len(events))
		}
		if events[0]["total"] != float64(1) || events[0]["runnable_total"] != float64(0) {
			t.Fatalf("counts = (total=%v, runnable_total=%v), want (1, 0)", events[0]["total"], events[0]["runnable_total"])
		}
	})

	t.Run("skips logging for empty queries, pagination, unknown problemType, and invalid params", func(t *testing.T) {
		logs := captureJSONLogs(t)
		for _, target := range []string{
			"/api/problems",
			"/api/problems?q=%20%20",
			"/api/problems?q=1000&cursor=1",
			"/api/problems?q=10845&cursor=50",
			"/api/problems?q=1000&problemType=unknown",
			"/api/problems?q=1000&limit=999",
			"/api/problems?q=1000&cursor=bad",
		} {
			req := httptest.NewRequest(http.MethodGet, target, nil)
			rec := httptest.NewRecorder()
			app.Handler().ServeHTTP(rec, req)
		}

		if events := parseSearchLogEvents(t, logs); len(events) != 0 {
			t.Fatalf("problem_search events = %v, want none", events)
		}
	})

	t.Run("truncates overly long multi-byte queries cleanly", func(t *testing.T) {
		logs := captureJSONLogs(t)
		longQuery := strings.Repeat("배", maxLoggedSearchQueryRunes+20)
		req := httptest.NewRequest(http.MethodGet, "/api/problems?q="+url.QueryEscape(longQuery), nil)
		rec := httptest.NewRecorder()
		app.Handler().ServeHTTP(rec, req)

		events := parseSearchLogEvents(t, logs)
		if len(events) != 1 {
			t.Fatalf("problem_search events = %d, want 1", len(events))
		}
		wantQuery := strings.Repeat("배", maxLoggedSearchQueryRunes)
		if events[0]["query"] != wantQuery {
			t.Fatalf("query = %q, want %q", events[0]["query"], wantQuery)
		}
		if events[0]["query_truncated"] != true {
			t.Fatalf("query_truncated = %v, want true", events[0]["query_truncated"])
		}
	})
}

func TestTruncateRunes(t *testing.T) {
	tests := []struct {
		name          string
		input         string
		maxRunes      int
		want          string
		wantTruncated bool
	}{
		{name: "exact limit", input: strings.Repeat("a", 128), maxRunes: 128, want: strings.Repeat("a", 128), wantTruncated: false},
		{name: "one over limit", input: strings.Repeat("a", 129), maxRunes: 128, want: strings.Repeat("a", 128), wantTruncated: true},
		{name: "multi-byte hangul", input: "가나다라", maxRunes: 3, want: "가나다", wantTruncated: true},
		{name: "invalid utf-8 byte", input: "a\xffbc", maxRunes: 3, want: "a\xffb", wantTruncated: true},
	}

	for _, tt := range tests {
		t.Run(tt.name, func(t *testing.T) {
			got, truncated := truncateRunes(tt.input, tt.maxRunes)
			if got != tt.want || truncated != tt.wantTruncated {
				t.Fatalf("truncateRunes(%q, %d) = (%q, %v), want (%q, %v)", tt.input, tt.maxRunes, got, truncated, tt.want, tt.wantTruncated)
			}
		})
	}
}

func TestListProblemsSearchHandlesSpacingPunctuationAndTokens(t *testing.T) {
	app := newTestApp(
		Settings{RateLimitMax: 200, RateLimitWindowS: 60},
		map[[2]string]Problem{
			{"boj", "1000"}:          {ProblemType: "boj", ExternalID: "1000", Title: "A+B", Runnable: true},
			{"boj", "10000"}:         {ProblemType: "boj", ExternalID: "10000", Title: "원 영역", Runnable: false},
			{"boj", "21000"}:         {ProblemType: "boj", ExternalID: "21000", Title: "Table", Runnable: true},
			{"boj", "31073"}:         {ProblemType: "boj", ExternalID: "31073", Title: "Dyslexia", Runnable: true},
			{"boj", "10950"}:         {ProblemType: "boj", ExternalID: "10950", Title: "A+B - 3", Runnable: true},
			{"boj", "15740"}:         {ProblemType: "boj", ExternalID: "15740", Title: "A+B - 9", Runnable: true},
			{"boj", "16428"}:         {ProblemType: "boj", ExternalID: "16428", Title: "A/B - 3", Runnable: true},
			{"boj", "2164"}:          {ProblemType: "boj", ExternalID: "2164", Title: "카드2", Runnable: true},
			{"boj", "2438"}:          {ProblemType: "boj", ExternalID: "2438", Title: "별 찍기 - 1", Runnable: true},
			{"boj", "2448"}:          {ProblemType: "boj", ExternalID: "2448", Title: "별 찍기 - 11", Runnable: false},
			{"boj", "10993"}:         {ProblemType: "boj", ExternalID: "10993", Title: "별 찍기 - 18", Runnable: true},
			{"boj", "10930"}:         {ProblemType: "boj", ExternalID: "10930", Title: "SHA-256", Runnable: true},
			{"boj", "14445"}:         {ProblemType: "boj", ExternalID: "14445", Title: "케이크(?) 자르기", Runnable: true},
			{"boj", "17179"}:         {ProblemType: "boj", ExternalID: "17179", Title: "케이크 자르기", Runnable: true},
			{"boj", "23881"}:         {ProblemType: "boj", ExternalID: "23881", Title: "알고리즘 수업 - 선택 정렬 1", Runnable: true},
			{"boj", "26084"}:         {ProblemType: "boj", ExternalID: "26084", Title: "DPS", Runnable: true},
			{"boj", "26085"}:         {ProblemType: "boj", ExternalID: "26085", Title: "Silver Lilypad Pond", Runnable: true},
			{"koi", "2019/1/high/2"}: {ProblemType: "koi", ExternalID: "2019/1/high/2", Title: "회문", Runnable: true},
			{"koi", "2019/2/high/2"}: {ProblemType: "koi", ExternalID: "2019/2/high/2", Title: "양팔 저울", Runnable: true},
			{"koi", "2019/2/high/4"}: {ProblemType: "koi", ExternalID: "2019/2/high/4", Title: "A-B", Runnable: true},
		},
		okStresserClient{},
	)

	tests := []struct {
		name        string
		query       string
		problemType string
		wantIDs     []string
	}{
		{name: "spacing omitted in hangul", query: "별찍", wantIDs: []string{"boj/2438", "boj/2448", "boj/10993"}},
		{name: "extra hangul spaces", query: "별 찍 기", wantIDs: []string{"boj/2438", "boj/2448", "boj/10993"}},
		{name: "title without dash punctuation", query: "별찍기 11", wantIDs: []string{"boj/2448"}},
		{name: "hyphenated english without hyphen", query: "sha256", wantIDs: []string{"boj/10930"}},
		{name: "unpunctuated title does not shadow punctuated sibling", query: "케이크 자르기", wantIDs: []string{"boj/14445", "boj/17179"}},
		{name: "stray trailing backslash on id", query: `2164\`, wantIDs: []string{"boj/2164"}},
		{name: "stray space-separated trailing punctuation", query: `2164 \`, wantIDs: []string{"boj/2164"}},
		{name: "stray trailing backslash on multi-token single digit", query: `별 찍기 - 1\`, wantIDs: []string{"boj/2438", "boj/2448", "boj/10993"}},
		{name: "stray backslash preserves internal operator", query: `a+b\`, wantIDs: []string{"boj/1000", "boj/10950", "boj/15740"}},
		{name: "space between problem type and id", query: "boj   1000", wantIDs: []string{"boj/1000", "boj/10000"}},
		{name: "spaced koi path preserves segment order and multiplicity", query: "koi 2019 2 high 2", wantIDs: []string{"koi/2019/2/high/2"}},
		{name: "missing repeated koi segment does not reuse segment", query: "koi 2019 1 1", wantIDs: []string{}},
		{name: "mixed koi type and slash path matches", query: "koi 2019/2/high/4", wantIDs: []string{"koi/2019/2/high/4"}},
		{name: "preserves plus operator with multi-token title filter", query: "a+b 9", wantIDs: []string{"boj/15740"}},
		{name: "multi-token title query skipping middle word", query: "알고리즘 선택 정렬", wantIDs: []string{"boj/23881"}},
		{name: "multi-token koi path query skipping round", query: "koi 2019 high 4", wantIDs: []string{"koi/2019/2/high/4"}},
		{name: "multi-token cross-field query uses titleAlnum", query: "boj sha256", wantIDs: []string{"boj/10930"}},
		{name: "full path id works in non-leading position", query: "a+b boj/1000", wantIDs: []string{"boj/1000"}},
		{name: "short ascii query does not glue across word boundaries", query: "dp", wantIDs: []string{"boj/26084"}},
		{name: "single-letter ascii tokens require whole words in multi-token fallback", query: "x y", wantIDs: []string{}},
		{name: "missing prefixed boj id does not match unrelated id", query: "boj/1073", wantIDs: []string{}},
		{name: "missing operator query under filter does not degrade to ab", query: "a+b", problemType: "koi", wantIDs: []string{}},
		{name: "spaced operator is not dropped during fallback", query: "a + b", problemType: "koi", wantIDs: []string{}},
		{name: "spaced operator preserves operator identity and order", query: "a - b 3", wantIDs: []string{}},
		{name: "spaced slash operator preserves operand order", query: "b / a 3", wantIDs: []string{}},
		{name: "single-letter symbol query does not degrade to single letter", query: "a#", wantIDs: []string{}},
		{name: "space-separated symbol does not degrade to single letter", query: "a #", wantIDs: []string{}},
		{name: "hyphenated digits do not glue into another number", query: "1-1", wantIDs: []string{}},
		{name: "numeric title qualifier does not match arbitrary id digits", query: "별찍기 99", wantIDs: []string{}},
		{name: "does not match across id and title boundary", query: "1000ab", wantIDs: []string{}},
		{name: "punctuation-only query returns empty", query: "///", wantIDs: []string{}},
	}

	for _, tt := range tests {
		t.Run(tt.name, func(t *testing.T) {
			params := url.Values{"q": {tt.query}}
			if tt.problemType != "" {
				params.Set("problemType", tt.problemType)
			}
			req := httptest.NewRequest(http.MethodGet, "/api/problems?"+params.Encode(), nil)
			rec := httptest.NewRecorder()
			app.Handler().ServeHTTP(rec, req)
			if rec.Code != http.StatusOK {
				t.Fatalf("status = %d, body = %s", rec.Code, rec.Body.String())
			}
			var got ProblemList
			if err := json.Unmarshal(rec.Body.Bytes(), &got); err != nil {
				t.Fatalf("json.Unmarshal() error = %v", err)
			}
			gotIDs := make([]string, 0, len(got.Problems))
			for _, p := range got.Problems {
				gotIDs = append(gotIDs, p.ProblemType+"/"+p.ExternalID)
			}
			if got.Total != len(tt.wantIDs) || !slices.Equal(gotIDs, tt.wantIDs) {
				t.Fatalf("query %q -> total=%d ids=%v, want %v", tt.query, got.Total, gotIDs, tt.wantIDs)
			}
		})
	}
}

func TestGetProblemNotFoundAndUnsupported(t *testing.T) {
	root := t.TempDir()
	bojDir := filepath.Join(root, "boj")
	if err := os.MkdirAll(bojDir, 0o755); err != nil {
		t.Fatal(err)
	}
	if err := os.WriteFile(
		filepath.Join(bojDir, "unsupported.yaml"),
		[]byte("schemaVersion: 1\ninteractive:\n  - 23043\n  - 1000\njoke:\n  - 23043\n"),
		0o644,
	); err != nil {
		t.Fatal(err)
	}
	unsupported, err := BuildUnsupportedProblems(root)
	if err != nil {
		t.Fatal(err)
	}

	catalog := map[[2]string]Problem{
		{"boj", "1000"}: {
			ProblemType:   "boj",
			ExternalID:    "1000",
			Title:         "A+B",
			TimeLimitMS:   2000,
			MemoryLimitMB: 256,
		},
	}
	app := NewAppWithTypeMetadata(
		Settings{RateLimitMax: 5, RateLimitWindowS: 10},
		catalog,
		nil,
		unsupported,
		okStresserClient{},
	)

	t.Run("missing problem returns problem_not_found", func(t *testing.T) {
		req := httptest.NewRequest(http.MethodGet, "/api/problems/boj/3333", nil)
		rec := httptest.NewRecorder()
		app.Handler().ServeHTTP(rec, req)

		if rec.Code != http.StatusNotFound {
			t.Fatalf("status = %d, want 404 (body=%s)", rec.Code, rec.Body.String())
		}
		var got errorResponse
		if err := json.Unmarshal(rec.Body.Bytes(), &got); err != nil {
			t.Fatalf("json.Unmarshal() error = %v", err)
		}
		if got.Code != errorCodeProblemNotFound {
			t.Fatalf("code = %q, want %q", got.Code, errorCodeProblemNotFound)
		}
		if len(got.UnsupportedReasons) != 0 {
			t.Fatalf("unsupportedReasons = %v, want empty", got.UnsupportedReasons)
		}
	})

	t.Run("unsupported missing problem returns problem_unsupported with reasons", func(t *testing.T) {
		req := httptest.NewRequest(http.MethodGet, "/api/problems/boj/23043", nil)
		rec := httptest.NewRecorder()
		app.Handler().ServeHTTP(rec, req)

		if rec.Code != http.StatusNotFound {
			t.Fatalf("status = %d, want 404 (body=%s)", rec.Code, rec.Body.String())
		}
		var got errorResponse
		if err := json.Unmarshal(rec.Body.Bytes(), &got); err != nil {
			t.Fatalf("json.Unmarshal() error = %v", err)
		}
		if got.Code != errorCodeProblemUnsupported {
			t.Fatalf("code = %q, want %q", got.Code, errorCodeProblemUnsupported)
		}
		wantReasons := []contracts.UnsupportedReason{
			contracts.UnsupportedReasonInteractive,
			contracts.UnsupportedReasonJoke,
		}
		if !slices.Equal(got.UnsupportedReasons, wantReasons) {
			t.Fatalf("unsupportedReasons = %v, want %v", got.UnsupportedReasons, wantReasons)
		}
	})

	t.Run("existing catalog problem still returns 200 even if listed in unsupported.yaml", func(t *testing.T) {
		req := httptest.NewRequest(http.MethodGet, "/api/problems/boj/1000", nil)
		rec := httptest.NewRecorder()
		app.Handler().ServeHTTP(rec, req)

		if rec.Code != http.StatusOK {
			t.Fatalf("status = %d, want 200 (body=%s)", rec.Code, rec.Body.String())
		}
	})
}
