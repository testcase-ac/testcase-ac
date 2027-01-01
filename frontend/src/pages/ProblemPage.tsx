import { useMutation, useQuery, useQueryClient } from "@tanstack/react-query";
import { ArrowLeft, ArrowRight, Check, ChevronDown, ExternalLink } from "lucide-react";
import { useEffect, useRef, useState, type FormEvent, type ReactNode } from "react";
import { Link, useParams } from "react-router-dom";

import { Badge } from "@/components/ui/badge";
import { Button } from "@/components/ui/button";
import { Card, CardContent, CardHeader, CardTitle } from "@/components/ui/card";
import { Switch } from "@/components/ui/switch";
import { SubmissionProgress } from "@/components/SubmissionProgress";
import { guessLanguage, resolveDetectedLanguage } from "@/lib/languageDetection";
import { usePersistentSettings } from "@/lib/persistentSettings";
import { defaultSource } from "@/lib/sourceTemplates";
import {
  recordCompileProgress,
  type DisplayedStressProgress,
} from "@/lib/stressProgress";
import { cn } from "@/lib/utils";
import { ApiError, getProblem, submitStress } from "../api";
import CodeEditor from "../components/CodeEditor";
import InputNumber from "../components/InputNumber";
import LanguageField from "../components/LanguageField";
import StressResultView from "../components/StressResult";
import { contributeIssueUrl, problemDirUrl, sourceFileUrl } from "../github";
import { useI18n, type Locale, type TranslationKey } from "../lib/i18n";
import { problemTypeLabel } from "../lib/typeMetadata";
import {
  isCppLanguageValue,
  type CodeInfo,
  type LanguageValue,
  type ProblemDetail,
  type StressProgress,
  type StressRequest,
  type TestcaseInfo,
  type TypeMetadata,
} from "../types";
import {
  ITERATIONS_DEFAULT,
  ITERATIONS_MAX,
  ITERATIONS_MIN,
  TOTAL_RUNTIME_LIMIT_DEFAULT_SECONDS,
  TOTAL_RUNTIME_LIMIT_MAX_SECONDS,
  TOTAL_RUNTIME_LIMIT_MIN_SECONDS,
} from "../types";

const PROBLEM_1000_DEFAULT_CPP_SOURCE = `#include <iostream>
using namespace std;

int main() {
    int a, b;
    cin >> a >> b;
    if (a % 2 == 1 && b % 2 == 1) {
        a--; // bug
    }
    cout << a + b << endl;
    return 0;
}
`;

function isBoj1000(problemType: string, externalId: string): boolean {
  return problemType === "boj" && externalId === "1000";
}

function initialLanguageForProblem({
  problemType,
  externalId,
  lastManualLanguage,
  lastManualCppLanguage,
}: {
  problemType: string;
  externalId: string;
  lastManualLanguage: LanguageValue;
  lastManualCppLanguage: LanguageValue;
}): LanguageValue {
  if (isBoj1000(problemType, externalId)) {
    return lastManualCppLanguage;
  }
  return lastManualLanguage;
}

function initialSourceForProblem({
  problemType,
  externalId,
  language,
}: {
  problemType: string;
  externalId: string;
  language: LanguageValue;
}): string {
  if (isBoj1000(problemType, externalId) && isCppLanguageValue(language)) {
    return PROBLEM_1000_DEFAULT_CPP_SOURCE;
  }
  return defaultSource(language);
}

function isUsingAutoFilledSource({
  source,
  problemType,
  externalId,
  language,
}: {
  source: string;
  problemType: string;
  externalId: string;
  language: LanguageValue;
}): boolean {
  return source.trim() === initialSourceForProblem({ problemType, externalId, language }).trim();
}

function buildStressRequest({
  source,
  language,
  outputOnly,
  selectedCorrectCode,
  selectedGenerators,
  selectedSinglegens,
  selectedTestcases,
  iterations,
  totalRuntimeLimitSeconds,
}: {
  source: string;
  language: LanguageValue;
  outputOnly: boolean;
  selectedCorrectCode: string | null;
  selectedGenerators: string[];
  selectedSinglegens: string[];
  selectedTestcases: string[];
  iterations: number;
  totalRuntimeLimitSeconds: number;
}): StressRequest {
  const request: StressRequest = {
    targetCode: source,
    targetCodeLang: language,
    correctCodeFilename: selectedCorrectCode ?? undefined,
    iterations: outputOnly ? 1 : iterations,
    totalRuntimeLimitSeconds,
  };
  if (!outputOnly) {
    request.generatorFilenames = selectedGenerators;
    request.singlegenFilenames = selectedSinglegens;
    request.testcaseFilenames = selectedTestcases;
  }
  return request;
}

function linkableSourceIdsForProblem(problem: ProblemDetail): string[] {
  return [
    ...problem.generators.map((code) => code.filename),
    ...problem.singlegens.map((code) => code.filename),
    ...problem.testcases.map((tc) => tc.filename),
  ];
}

function clampIterations(value: number): number {
  if (!Number.isFinite(value)) return ITERATIONS_DEFAULT;
  return Math.min(ITERATIONS_MAX, Math.max(ITERATIONS_MIN, Math.floor(value)));
}

function clampTotalRuntimeLimitSeconds(value: number): number {
  if (!Number.isFinite(value)) return TOTAL_RUNTIME_LIMIT_DEFAULT_SECONDS;
  return Math.min(
    TOTAL_RUNTIME_LIMIT_MAX_SECONDS,
    Math.max(TOTAL_RUNTIME_LIMIT_MIN_SECONDS, Math.floor(value)),
  );
}

export function shouldRetryProblemQuery(failureCount: number, error: unknown): boolean {
  if (error instanceof ApiError && error.status === 404) {
    return false;
  }
  return failureCount < 1;
}

function fallbackExternalLink(problemType: string, externalId: string): string | null {
  if (problemType === "boj" && /^[1-9]\d*$/.test(externalId)) {
    return `https://www.acmicpc.net/problem/${externalId}`;
  }
  return null;
}

function contributeGuideUrl(locale: Locale): string {
  return locale === "ko"
    ? "https://help.testcase.ac/docs/contribute/"
    : "https://help.testcase.ac/en/docs/contribute/";
}

export function ProblemNotFoundState({
  problemType,
  externalId,
  typeMetadata,
  error,
}: {
  problemType: string;
  externalId: string;
  typeMetadata?: TypeMetadata;
  error: ApiError;
}) {
  const { locale, t } = useI18n();
  const typeLabel = problemTypeLabel(problemType, typeMetadata);
  const problemLabel = `${typeLabel} ${externalId}`.trim();
  const reasons = error.unsupportedReasons ?? [];
  const isUnsupported = error.code === "problem_unsupported";
  const externalLink = fallbackExternalLink(problemType, externalId);
  const issueUrl = contributeIssueUrl(problemType, externalId, locale);

  return (
    <section className="mx-auto max-w-2xl space-y-6 py-4 sm:py-8">
      <header className="space-y-2">
        <div className="flex flex-wrap items-center gap-2">
          <Badge variant="secondary">{typeLabel}</Badge>
          <span className="font-mono text-base text-muted-foreground">{externalId}</span>
        </div>
        {externalLink && (
          <div className="flex flex-wrap gap-x-4 gap-y-2 text-sm text-muted-foreground">
            <a
              href={externalLink}
              target="_blank"
              rel="noreferrer"
              className="inline-flex items-center gap-1.5 text-muted-foreground hover:text-foreground"
            >
              {t("problem.externalLink")}
              <ExternalLink className="h-3.5 w-3.5" aria-hidden />
            </a>
          </div>
        )}
      </header>

      <div className="space-y-5">
        <p className="text-muted-foreground">
          {t(
            isUnsupported
              ? "problem.unsupported.description"
              : "problem.notFound.description",
            { problem: problemLabel },
          )}
        </p>
        {isUnsupported && reasons.length > 0 && (
          <div className="flex flex-wrap items-center gap-2">
            <span className="text-sm text-muted-foreground">
              {t("problem.unsupported.reasonLabel")}
            </span>
            {reasons.map((reason) => (
              <Badge key={reason} variant="outline">
                {t(`problem.unsupported.reason.${reason}`)}
              </Badge>
            ))}
          </div>
        )}
        {!isUnsupported && (
          <div className="space-y-3">
            <div className="overflow-hidden rounded-lg border bg-card">
              <div className="border-b bg-muted/40 px-4 py-2.5 text-sm font-semibold text-foreground">
                {t("problem.notFound.contribute.heading")}
              </div>
              <div className="divide-y">
                {issueUrl && (
                  <div className="flex flex-col gap-3 px-4 py-3.5 sm:flex-row sm:items-center sm:justify-between">
                    <div>
                      <div className="text-sm font-semibold text-foreground">
                        {t("problem.notFound.issue.title")}
                      </div>
                      <p className="mt-0.5 text-sm text-muted-foreground">
                        {t("problem.notFound.issue.description")}
                      </p>
                    </div>
                    <Button asChild size="sm" className="w-fit shrink-0 sm:w-56">
                      <a
                        href={issueUrl}
                        target="_blank"
                        rel="noreferrer"
                        className="hover:no-underline"
                      >
                        {t("problem.notFound.issue.link")}
                        <ExternalLink aria-hidden />
                      </a>
                    </Button>
                  </div>
                )}
                <div className="flex flex-col gap-3 px-4 py-3.5 sm:flex-row sm:items-center sm:justify-between">
                  <div>
                    <div className="text-sm font-semibold text-foreground">
                      {t("problem.notFound.guide.title")}
                    </div>
                    <p className="mt-0.5 text-sm text-muted-foreground">
                      {t("problem.notFound.guide.description")}
                    </p>
                  </div>
                  <Button asChild variant="outline" size="sm" className="w-fit shrink-0 sm:w-56">
                    <a
                      href={contributeGuideUrl(locale)}
                      target="_blank"
                      rel="noreferrer"
                      className="text-foreground hover:no-underline"
                    >
                      {t("problem.notFound.guide.link")}
                      <ExternalLink aria-hidden />
                    </a>
                  </Button>
                </div>
              </div>
            </div>

            <div className="flex flex-col gap-3 rounded-lg border border-dashed bg-muted/30 px-4 py-3 sm:flex-row sm:items-center sm:justify-between">
              <div>
                <div className="text-sm font-medium text-foreground">
                  {t("problem.notFound.custom.title")}
                </div>
                <p className="text-xs text-muted-foreground">
                  {t("problem.notFound.custom.description")}
                </p>
              </div>
              <Button asChild variant="secondary" size="sm" className="w-fit shrink-0 sm:w-56">
                <Link to="/custom-invocation" className="hover:no-underline">
                  {t("home.custom.link")}
                  <ArrowRight aria-hidden />
                </Link>
              </Button>
            </div>
          </div>
        )}
        <div>
          <Link
            to="/"
            className="inline-flex items-center gap-1.5 text-sm text-muted-foreground hover:text-foreground hover:no-underline"
          >
            <ArrowLeft className="h-3.5 w-3.5" aria-hidden />
            {t("problem.back.button")}
          </Link>
        </div>
      </div>
    </section>
  );
}

export default function ProblemPage() {
  const { problemType = "", externalId = "" } = useParams();

  return <ProblemWorkspace key={`${problemType}/${externalId}`} externalId={externalId} problemType={problemType} />;
}

export function ProblemWorkspace({
  problemType,
  externalId,
  typeMetadata,
}: {
  problemType: string;
  externalId: string;
  typeMetadata?: TypeMetadata;
}) {
  const { t } = useI18n();
  const queryClient = useQueryClient();
  const {
    useLanguageAutodetect,
    setUseLanguageAutodetect,
    lastManualLanguage,
    lastManualCppLanguage,
    setLastManualLanguage,
    setLastManualCppLanguage,
  } = usePersistentSettings();
  const problemQuery = useQuery({
    queryKey: ["problem", problemType, externalId],
    queryFn: () => getProblem(problemType, externalId),
    enabled: Boolean(problemType && externalId),
    retry: shouldRetryProblemQuery,
  });

  const initialLanguage = initialLanguageForProblem({
    problemType,
    externalId,
    lastManualLanguage,
    lastManualCppLanguage,
  });
  const [language, setLanguage] = useState<LanguageValue>(initialLanguage);
  const [source, setSource] = useState(() =>
    initialSourceForProblem({ problemType, externalId, language: initialLanguage }),
  );
  const [advancedOpen, setAdvancedOpen] = useState(false);
  const [selectedCorrectCode, setSelectedCorrectCode] = useState<string | null>(null);
  const [selectedGenerators, setSelectedGenerators] = useState<string[]>([]);
  const [selectedSinglegens, setSelectedSinglegens] = useState<string[]>([]);
  const [selectedTestcases, setSelectedTestcases] = useState<string[]>([]);
  const [iterations, setIterations] = useState<number>(ITERATIONS_DEFAULT);
  const [totalRuntimeLimitSeconds, setTotalRuntimeLimitSeconds] = useState<number>(
    TOTAL_RUNTIME_LIMIT_DEFAULT_SECONDS,
  );
  const [lastSubmittedRequest, setLastSubmittedRequest] = useState<string | null>(null);
  const [submittedCorrectCode, setSubmittedCorrectCode] = useState<string | null>(null);
  const [progress, setProgress] = useState<DisplayedStressProgress | null>(null);
  const [compileProgress, setCompileProgress] = useState<StressProgress[]>([]);
  const activeController = useRef<AbortController | null>(null);
  const stressMutation = useMutation({
    mutationFn: ({ payload, controller }: { payload: StressRequest; controller: AbortController }) =>
      submitStress(
        problemType,
        externalId,
        payload,
        (next) => {
          setProgress(next);
          setCompileProgress((previous) => recordCompileProgress(previous, next));
        },
        controller.signal,
      ),
    onSettled: (_data, error, variables) => {
      if (activeController.current === variables.controller) {
        activeController.current = null;
        setProgress(error ? null : { stage: "completed" });
      }
      return queryClient.invalidateQueries({ queryKey: ["problem", problemType, externalId] });
    },
  });

  useEffect(() => {
    if (!problemQuery.data) return;
    setSelectedCorrectCode(problemQuery.data.correctCodes[0]?.filename ?? null);
    setSelectedGenerators(
      problemQuery.data.outputOnly ? [] : problemQuery.data.generators.map((code) => code.filename),
    );
    setSelectedSinglegens(
      problemQuery.data.outputOnly ? [] : problemQuery.data.singlegens.map((code) => code.filename),
    );
    setSelectedTestcases(
      problemQuery.data.outputOnly ? [] : problemQuery.data.testcases.map((tc) => tc.filename),
    );
  }, [problemQuery.data]);

  useEffect(() => {
    if (!useLanguageAutodetect) return;
    const guessedLanguage = guessLanguage(source);
    if (!guessedLanguage) return;
    const detectedLanguage = resolveDetectedLanguage(guessedLanguage, lastManualCppLanguage);
    if (detectedLanguage !== language) {
      setLanguage(detectedLanguage);
    }
  }, [language, lastManualCppLanguage, source, useLanguageAutodetect]);

  useEffect(() => () => activeController.current?.abort(), []);

  function handleManualLanguageChange(next: LanguageValue) {
    if (isUsingAutoFilledSource({ source, problemType, externalId, language })) {
      setSource(initialSourceForProblem({ problemType, externalId, language: next }));
    }
    setLastManualLanguage(next);
    if (isCppLanguageValue(next)) {
      setLastManualCppLanguage(next);
    }
    setLanguage(next);
  }

  function onSubmit(e: FormEvent) {
    e.preventDefault();
    const payload = buildStressRequest({
      source,
      language,
      outputOnly: problemQuery.data?.outputOnly ?? false,
      selectedCorrectCode,
      selectedGenerators,
      selectedSinglegens,
      selectedTestcases,
      iterations: clampIterations(iterations),
      totalRuntimeLimitSeconds: clampTotalRuntimeLimitSeconds(totalRuntimeLimitSeconds),
    });
    activeController.current?.abort();
    const controller = new AbortController();
    activeController.current = controller;
    stressMutation.reset();
    setProgress({ stage: "preparing" });
    setCompileProgress([]);
    setSubmittedCorrectCode(selectedCorrectCode);
    setLastSubmittedRequest(JSON.stringify(payload));
    stressMutation.mutate({ payload, controller });
  }

  if (problemQuery.error instanceof ApiError && problemQuery.error.status === 404) {
    return (
      <ProblemNotFoundState
        problemType={problemType}
        externalId={externalId}
        typeMetadata={typeMetadata}
        error={problemQuery.error}
      />
    );
  }

  const loadError = problemQuery.error instanceof Error ? problemQuery.error.message : null;
  if (loadError) {
    return (
      <section className="space-y-4">
        <p className="text-sm font-medium text-destructive">
          {t("problem.loadFailed", { message: loadError })}
        </p>
        <Button asChild variant="outline">
          <Link to="/">{t("problem.back.button")}</Link>
        </Button>
      </section>
    );
  }

  const problem = problemQuery.data ?? null;
  if (!problem) {
    return <p className="text-sm text-muted-foreground">{t("problem.loading")}</p>;
  }

  const submitting = stressMutation.isPending;
  const selectedProviderCount =
    selectedGenerators.length + selectedSinglegens.length + selectedTestcases.length;
  const providerSelectionRequired = !problem.outputOnly;
  const repoDir = problemDirUrl(problem.problemType, problem.externalId);
  const linkableSourceIds = linkableSourceIdsForProblem(problem);
  const currentRequest = JSON.stringify(
    buildStressRequest({
      source,
      language,
      outputOnly: problem.outputOnly,
      selectedCorrectCode,
      selectedGenerators,
      selectedSinglegens,
      selectedTestcases,
      iterations: clampIterations(iterations),
      totalRuntimeLimitSeconds: clampTotalRuntimeLimitSeconds(totalRuntimeLimitSeconds),
    }),
  );
  const showLatestResponse = currentRequest === lastSubmittedRequest;
  const submitError = showLatestResponse ? formatSubmitError(stressMutation.error, t) : null;
  const result = showLatestResponse ? stressMutation.data ?? null : null;
  const submitLabel = submitting ? t("problem.submitting") : t("problem.submit");

  return (
    <section className="space-y-6">
      <header className="space-y-5">
        <div className="space-y-2">
          <div className="flex flex-wrap items-center gap-2">
            <Badge variant="secondary">
              {problemTypeLabel(problem.problemType, typeMetadata)}
            </Badge>
            <span className="font-mono text-base text-muted-foreground">{problem.externalId}</span>
          </div>
          <h1 className="text-3xl font-semibold">{problem.title || problem.externalId}</h1>
          <div className="flex flex-wrap gap-x-4 gap-y-2 text-sm text-muted-foreground">
            {problem.externalLink && (
              <a
                href={problem.externalLink}
                target="_blank"
                rel="noreferrer"
                className="inline-flex items-center gap-1.5 hover:text-foreground"
              >
                {t("problem.externalLink")}
                <ExternalLink className="h-3.5 w-3.5" aria-hidden />
              </a>
            )}
            {repoDir && (
              <a
                href={repoDir}
                target="_blank"
                rel="noreferrer"
                className="inline-flex items-center gap-1.5 hover:text-foreground"
              >
                {t("problem.viewOnGitHub")}
                <ExternalLink className="h-3.5 w-3.5" aria-hidden />
              </a>
            )}
          </div>
        </div>
        <dl className="flex flex-wrap gap-x-5 gap-y-1 text-sm">
          <div className="flex items-baseline gap-1.5">
            <dt className="text-muted-foreground">{t("problem.timeLimit")}</dt>
            <dd className="font-medium tabular-nums">
              {problem.timeLimitMs.toLocaleString()} ms
            </dd>
          </div>
          <div className="flex items-baseline gap-1.5">
            <dt className="text-muted-foreground">{t("problem.memoryLimit")}</dt>
            <dd className="font-medium tabular-nums">
              {problem.memoryLimitMb.toLocaleString()} MB
            </dd>
          </div>
          <div className="flex items-baseline gap-1.5">
            <dt className="text-muted-foreground">{t("problem.totalExecutionCount")}</dt>
            <dd className="font-medium tabular-nums">
              {problem.totalExecutionCount?.toLocaleString() ?? "-"}
            </dd>
          </div>
        </dl>
      </header>

      {problem.description && (
        <div className="whitespace-pre-wrap rounded-md border bg-muted/40 p-5 text-base leading-7">
          {problem.description}
        </div>
      )}

      <Card>
        <CardHeader>
          <CardTitle className="text-lg">{t("problem.trySolution")}</CardTitle>
        </CardHeader>
        <CardContent>
          <form className="space-y-4" onSubmit={onSubmit}>
            <div className="flex flex-wrap items-center gap-3">
              <LanguageField
                id="lang"
                value={language}
                onChange={handleManualLanguageChange}
                orientation="horizontal"
              />
              <label className="flex items-center gap-2 text-sm text-muted-foreground">
                <Switch
                  checked={useLanguageAutodetect}
                  onCheckedChange={setUseLanguageAutodetect}
                  aria-label={t("problem.languageAutodetect")}
                />
                <span>{t("problem.languageAutodetect")}</span>
              </label>
            </div>

            <CodeEditor value={source} onChange={setSource} language={language} />

            <AdvancedStressOptions
              problem={problem}
              open={advancedOpen}
              setOpen={setAdvancedOpen}
              selectedCorrectCode={selectedCorrectCode}
              setSelectedCorrectCode={setSelectedCorrectCode}
              selectedGenerators={selectedGenerators}
              setSelectedGenerators={setSelectedGenerators}
              selectedSinglegens={selectedSinglegens}
              setSelectedSinglegens={setSelectedSinglegens}
              selectedTestcases={selectedTestcases}
              setSelectedTestcases={setSelectedTestcases}
              iterations={iterations}
              setIterations={setIterations}
              totalRuntimeLimitSeconds={totalRuntimeLimitSeconds}
              setTotalRuntimeLimitSeconds={setTotalRuntimeLimitSeconds}
            />

            {providerSelectionRequired && selectedProviderCount === 0 && (
              <p className="text-sm font-medium text-destructive">
                {t("problem.providers.noneSelected")}
              </p>
            )}

            <div className="flex flex-col items-end gap-2">
              <Button
                type="submit"
                disabled={
                  submitting ||
                  !source.trim() ||
                  (providerSelectionRequired && selectedProviderCount === 0) ||
                  !selectedCorrectCode
                }
              >
                {submitLabel}
              </Button>
              {progress && (
                <SubmissionProgress
                  progress={progress}
                  compileProgress={compileProgress}
                  problem={problem}
                  selectedCorrectCode={submittedCorrectCode}
                  t={t}
                />
              )}
            </div>
          </form>
        </CardContent>
      </Card>

      {submitError && <p className="text-sm font-medium text-destructive">{submitError}</p>}
      {result && (
        <StressResultView
          result={result}
          problemType={problem.problemType}
          externalId={problem.externalId}
          linkableSourceIds={linkableSourceIds}
        />
      )}
    </section>
  );
}

function formatSubmitError(
  error: Error | null,
  t: (key: TranslationKey, values?: Record<string, string | number>) => string,
): string | null {
  if (!error) return null;
  if (error instanceof ApiError && error.status === 429) {
    return t("problem.rateLimited", { message: error.message });
  }
  return error.message || t("problem.unknownError");
}

function AdvancedStressOptions({
  problem,
  open,
  setOpen,
  selectedCorrectCode,
  setSelectedCorrectCode,
  selectedGenerators,
  setSelectedGenerators,
  selectedSinglegens,
  setSelectedSinglegens,
  selectedTestcases,
  setSelectedTestcases,
  iterations,
  setIterations,
  totalRuntimeLimitSeconds,
  setTotalRuntimeLimitSeconds,
}: {
  problem: ProblemDetail;
  open: boolean;
  setOpen: (open: boolean) => void;
  selectedCorrectCode: string | null;
  setSelectedCorrectCode: (filename: string | null) => void;
  selectedGenerators: string[];
  setSelectedGenerators: (filenames: string[]) => void;
  selectedSinglegens: string[];
  setSelectedSinglegens: (filenames: string[]) => void;
  selectedTestcases: string[];
  setSelectedTestcases: (filenames: string[]) => void;
  iterations: number;
  setIterations: (n: number) => void;
  totalRuntimeLimitSeconds: number;
  setTotalRuntimeLimitSeconds: (n: number) => void;
}) {
  const { t } = useI18n();
  const summaryItems = problem.outputOnly
    ? [
        t("problem.summary.outputOnly"),
        t("problem.summary.totalRuntimeLimit", {
          seconds: clampTotalRuntimeLimitSeconds(totalRuntimeLimitSeconds),
        }),
      ]
    : [
        t("problem.summary.iterations", { count: clampIterations(iterations) }),
        t("problem.summary.totalRuntimeLimit", {
          seconds: clampTotalRuntimeLimitSeconds(totalRuntimeLimitSeconds),
        }),
        t("problem.summary.generators", { count: selectedGenerators.length }),
        t("problem.summary.singlegens", { count: selectedSinglegens.length }),
        t("problem.summary.testcases", { count: selectedTestcases.length }),
      ];
  const summary = summaryItems.filter(Boolean).join(" · ") || t("problem.summary.none");

  return (
    <div className="rounded-md border bg-muted/20">
      <button
        type="button"
        onClick={() => setOpen(!open)}
        className="flex w-full items-start justify-between gap-4 px-4 py-3 text-left"
        aria-expanded={open}
      >
        <div className="space-y-1">
          <div className="text-base font-medium">{t("problem.advanced.title")}</div>
          <div className="text-sm text-muted-foreground">{summary}</div>
        </div>
        <ChevronDown className={cn("mt-0.5 h-4 w-4 shrink-0 text-muted-foreground transition-transform", open && "rotate-180")} />
      </button>

      {open && (
        <div className="space-y-5 border-t px-4 py-4">
          {!problem.outputOnly && <IterationsField value={iterations} onChange={setIterations} />}
          <TotalRuntimeLimitField
            value={totalRuntimeLimitSeconds}
            onChange={setTotalRuntimeLimitSeconds}
          />

          <SelectableCodeGroup
            label={t("problem.option.correct")}
            codes={problem.correctCodes}
            selected={selectedCorrectCode}
            onSelect={setSelectedCorrectCode}
            problemType={problem.problemType}
            externalId={problem.externalId}
          />

          {!problem.outputOnly && (
            <>
              <SelectableFileGroup
                label={t("problem.providers.generators")}
                files={problem.generators}
                selected={selectedGenerators}
                onChange={setSelectedGenerators}
                problemType={problem.problemType}
                externalId={problem.externalId}
              />

              <SelectableFileGroup
                label={t("problem.providers.singlegens")}
                files={problem.singlegens}
                selected={selectedSinglegens}
                onChange={setSelectedSinglegens}
                problemType={problem.problemType}
                externalId={problem.externalId}
              />

              <SelectableTestcaseGroup
                label={t("problem.providers.testcases")}
                files={problem.testcases}
                selected={selectedTestcases}
                onChange={setSelectedTestcases}
                problemType={problem.problemType}
                externalId={problem.externalId}
              />
            </>
          )}

          {problem.isSpecialJudge && (
            <ReferenceFileGroup
              label={t("problem.providers.checker")}
              file={problem.checker}
              hint={t("problem.reference.checkerHint")}
              problemType={problem.problemType}
              externalId={problem.externalId}
            />
          )}

          {!problem.outputOnly && (
            <ReferenceFileGroup
              label={t("problem.providers.validator")}
              file={problem.validator}
              hint={t("problem.reference.validatorHint")}
              problemType={problem.problemType}
              externalId={problem.externalId}
            />
          )}
        </div>
      )}
    </div>
  );
}

function SelectableCodeGroup({
  label,
  codes,
  selected,
  onSelect,
  problemType,
  externalId,
}: {
  label: string;
  codes: CodeInfo[];
  selected: string | null;
  onSelect: (filename: string) => void;
  problemType: string;
  externalId: string;
}) {
  const { t } = useI18n();
  const [warning, setWarning] = useState(false);
  const warningTimer = useRef<number | null>(null);

  function handleClick(filename: string) {
    if (selected === filename) {
      setWarning(true);
      if (warningTimer.current) window.clearTimeout(warningTimer.current);
      warningTimer.current = window.setTimeout(() => setWarning(false), 3000);
      return;
    }
    setWarning(false);
    onSelect(filename);
  }

  useEffect(() => {
    return () => {
      if (warningTimer.current) window.clearTimeout(warningTimer.current);
    };
  }, []);

  return (
    <SelectionGroupShell label={label}>
      {codes.length === 0 ? (
        <p className="text-xs text-muted-foreground">{t("problem.providers.none")}</p>
      ) : (
        <>
          <FileChipGrid>
            {codes.map((code) => (
              <SelectableFileChip
                key={code.filename}
                filename={code.filename}
                authorName={code.authorName}
                selected={selected === code.filename}
                onClick={() => handleClick(code.filename)}
                url={sourceFileUrl(problemType, externalId, code.filename)}
              />
            ))}
          </FileChipGrid>
          {warning && (
            <p className="text-xs font-medium text-destructive">
              {t("problem.correct.cannotDeselect")}
            </p>
          )}
        </>
      )}
    </SelectionGroupShell>
  );
}

function SelectableFileGroup({
  label,
  files,
  selected,
  onChange,
  problemType,
  externalId,
}: {
  label: string;
  files: CodeInfo[];
  selected: string[];
  onChange: (filenames: string[]) => void;
  problemType: string;
  externalId: string;
}) {
  const { t } = useI18n();

  function toggle(filename: string) {
    onChange(
      selected.includes(filename)
        ? selected.filter((name) => name !== filename)
        : [...selected, filename],
    );
  }

  return (
    <SelectionGroupShell label={label}>
      {files.length === 0 ? (
        <p className="text-xs text-muted-foreground">{t("problem.providers.none")}</p>
      ) : (
        <FileChipGrid>
          {files.map((file) => (
            <SelectableFileChip
              key={file.filename}
              filename={file.filename}
              authorName={file.authorName}
              selected={selected.includes(file.filename)}
              onClick={() => toggle(file.filename)}
              url={sourceFileUrl(problemType, externalId, file.filename)}
            />
          ))}
        </FileChipGrid>
      )}
    </SelectionGroupShell>
  );
}

function SelectableTestcaseGroup({
  label,
  files,
  selected,
  onChange,
  problemType,
  externalId,
}: {
  label: string;
  files: TestcaseInfo[];
  selected: string[];
  onChange: (filenames: string[]) => void;
  problemType: string;
  externalId: string;
}) {
  const { t } = useI18n();

  function toggle(filename: string) {
    onChange(
      selected.includes(filename)
        ? selected.filter((name) => name !== filename)
        : [...selected, filename],
    );
  }

  return (
    <SelectionGroupShell label={label}>
      {files.length === 0 ? (
        <p className="text-xs text-muted-foreground">{t("problem.providers.none")}</p>
      ) : (
        <FileChipGrid>
          {files.map((file) => (
            <SelectableFileChip
              key={file.filename}
              filename={file.filename}
              authorName={file.authorName}
              selected={selected.includes(file.filename)}
              onClick={() => toggle(file.filename)}
              url={sourceFileUrl(problemType, externalId, file.filename)}
            />
          ))}
        </FileChipGrid>
      )}
    </SelectionGroupShell>
  );
}

function ReferenceFileGroup({
  label,
  file,
  hint,
  problemType,
  externalId,
}: {
  label: string;
  file: CodeInfo | null;
  hint: string;
  problemType: string;
  externalId: string;
}) {
  const { t } = useI18n();

  return (
    <SelectionGroupShell label={label} hint={hint}>
      {file ? (
        <FileChipGrid>
          <ReferenceFileChip
            filename={file.filename}
            authorName={file.authorName}
            url={sourceFileUrl(problemType, externalId, file.filename)}
          />
        </FileChipGrid>
      ) : (
        <p className="text-xs text-muted-foreground">{t("problem.providers.none")}</p>
      )}
    </SelectionGroupShell>
  );
}

function IterationsField({
  value,
  onChange,
}: {
  value: number;
  onChange: (n: number) => void;
}) {
  const { t } = useI18n();
  return (
    <SelectionGroupShell
      label={t("problem.iterations.label")}
      hint={t("problem.iterations.hint", { min: ITERATIONS_MIN, max: ITERATIONS_MAX })}
    >
      <InputNumber
        min={ITERATIONS_MIN}
        max={ITERATIONS_MAX}
        fallback={ITERATIONS_DEFAULT}
        value={value}
        onChange={onChange}
        className="w-32 text-sm"
      />
    </SelectionGroupShell>
  );
}

function TotalRuntimeLimitField({
  value,
  onChange,
}: {
  value: number;
  onChange: (n: number) => void;
}) {
  const { t } = useI18n();
  return (
    <SelectionGroupShell
      label={t("problem.totalRuntimeLimit.label")}
      hint={t("problem.totalRuntimeLimit.hint", {
        max: TOTAL_RUNTIME_LIMIT_MAX_SECONDS,
      })}
    >
      <InputNumber
        min={TOTAL_RUNTIME_LIMIT_MIN_SECONDS}
        max={TOTAL_RUNTIME_LIMIT_MAX_SECONDS}
        fallback={TOTAL_RUNTIME_LIMIT_DEFAULT_SECONDS}
        value={value}
        onChange={onChange}
        className="w-32 text-sm"
      />
    </SelectionGroupShell>
  );
}

function SelectionGroupShell({
  label,
  hint,
  children,
}: {
  label: string;
  hint?: string;
  children: ReactNode;
}) {
  return (
    <div className="space-y-2">
      <div className="space-y-1">
        <div className="text-xs font-medium uppercase tracking-wide text-muted-foreground">{label}</div>
        {hint && <div className="max-w-lg text-[11px] leading-5 text-muted-foreground/80">{hint}</div>}
      </div>
      {children}
    </div>
  );
}

function FileChipGrid({ children }: { children: ReactNode }) {
  return <div className="grid gap-2 md:grid-cols-2 xl:grid-cols-3">{children}</div>;
}

function SelectableFileChip({
  filename,
  authorName,
  selected,
  onClick,
  url,
}: {
  filename: string;
  authorName?: string | null;
  selected: boolean;
  onClick: () => void;
  url: string | null;
}) {
  const { t } = useI18n();

  return (
    <div
      className={cn(
        "flex min-w-0 overflow-hidden rounded-md border transition-colors",
        selected
          ? "border-foreground bg-accent"
          : "border-border bg-background hover:border-foreground/40",
      )}
    >
      <button
        type="button"
        className="flex min-w-0 flex-1 items-center gap-3 px-3 py-2 text-left"
        onClick={onClick}
        aria-pressed={selected}
      >
        <span
          className={cn(
            "flex h-4 w-4 shrink-0 items-center justify-center rounded-sm border transition-colors",
            selected
              ? "border-foreground bg-foreground text-background"
              : "border-muted-foreground/50 bg-background",
          )}
          aria-hidden
        >
          {selected && <Check className="h-3 w-3" strokeWidth={3} />}
        </span>
        <span className="min-w-0 flex-1">
          <span className="block truncate font-mono text-xs">{filename}</span>
          <span className="block truncate text-[11px] text-muted-foreground">
            {authorName || t("problem.author.unknown")}
          </span>
        </span>
      </button>
      {url && (
        <a
          href={url}
          target="_blank"
          rel="noreferrer"
          className="flex items-center border-l px-3 text-muted-foreground transition-colors hover:text-foreground"
          aria-label={`${t("problem.link.view")}: ${filename}`}
          onClick={(event) => event.stopPropagation()}
        >
          <ExternalLink className="h-3.5 w-3.5" />
        </a>
      )}
    </div>
  );
}

function ReferenceFileChip({
  filename,
  authorName,
  url,
}: {
  filename: string;
  authorName?: string | null;
  url: string | null;
}) {
  const { t } = useI18n();

  return (
    <div className="flex min-w-0 overflow-hidden rounded-md border border-dashed border-border/70 bg-muted/30">
      <div className="min-w-0 flex-1 px-3 py-2">
        <div className="truncate font-mono text-xs text-muted-foreground">{filename}</div>
        <div className="truncate text-[11px] text-muted-foreground/80">
          {authorName || t("problem.author.unknown")}
        </div>
      </div>
      {url && (
        <a
          href={url}
          target="_blank"
          rel="noreferrer"
          className="flex items-center border-l border-border/70 px-3 text-muted-foreground transition-colors hover:text-foreground"
          aria-label={`${t("problem.link.view")}: ${filename}`}
        >
          <ExternalLink className="h-3.5 w-3.5" />
        </a>
      )}
    </div>
  );
}
