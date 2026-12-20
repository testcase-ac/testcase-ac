import { skipToken, useQuery, useQueryClient } from "@tanstack/react-query";
import { ChevronRight, Search } from "lucide-react";
import { useEffect, useRef, useState } from "react";
import { Link } from "react-router-dom";

import { Badge } from "@/components/ui/badge";
import { Button } from "@/components/ui/button";
import { Input } from "@/components/ui/input";
import { listProblems } from "../api";
import ProblemStatusBadge from "../components/ProblemStatusBadge";
import { useI18n } from "../lib/i18n";
import { problemHref } from "../lib/problemLinks";
import type { ProblemTypeSummary } from "../types";

const PAGE_SIZE = 50;
const SEARCH_DEBOUNCE_MS = 300;

interface SearchState {
  query: string;
  pageIndex: number;
  pageCursors: string[];
}

const INITIAL_SEARCH_STATE: SearchState = {
  query: "",
  pageIndex: 0,
  pageCursors: [""],
};

function normalizeSearchQuery(value: string): string {
  return value.trim().toLowerCase();
}

export default function HomePage() {
  const { t } = useI18n();
  const [inputQuery, setInputQuery] = useState("");
  const [search, setSearch] = useState<SearchState>(INITIAL_SEARCH_STATE);
  const debounceTimerRef = useRef<number | undefined>(undefined);
  const normalizedQuery = normalizeSearchQuery(inputQuery);
  const isSearchPending = normalizedQuery !== search.query;

  const queryClient = useQueryClient();
  const currentCursor = search.pageCursors[search.pageIndex] ?? "";
  const problemsQuery = useQuery({
    queryKey: ["problems", { query: search.query, cursor: currentCursor, limit: PAGE_SIZE }],
    queryFn: async ({ signal }) => {
      const data = await listProblems(
        { q: search.query, limit: PAGE_SIZE, cursor: currentCursor },
        signal,
      );
      if (data.problemTypes.length > 0) {
        queryClient.setQueryData(["problemTypes"], data.problemTypes);
      }
      return data;
    },
  });
  const { data: cachedProblemTypes = [] } = useQuery<ProblemTypeSummary[]>({
    queryKey: ["problemTypes"],
    queryFn: skipToken,
    gcTime: Infinity,
  });
  const problems = problemsQuery.data?.problems ?? [];
  const problemTypes = problemsQuery.data?.problemTypes ?? cachedProblemTypes;
  const nextCursor = problemsQuery.data?.nextCursor ?? null;
  const totalProblems = problemsQuery.data?.total ?? null;
  const loading = problemsQuery.isPending;
  const error = problemsQuery.error instanceof Error ? problemsQuery.error.message : null;

  useEffect(() => () => window.clearTimeout(debounceTimerRef.current), []);

  function commitSearch(rawValue: string) {
    window.clearTimeout(debounceTimerRef.current);
    const nextQuery = normalizeSearchQuery(rawValue);
    setSearch((current) =>
      current.query === nextQuery
        ? current
        : { query: nextQuery, pageIndex: 0, pageCursors: [""] },
    );
  }

  function onQueryChange(value: string) {
    setInputQuery(value);
    window.clearTimeout(debounceTimerRef.current);
    if (normalizeSearchQuery(value) === "") {
      commitSearch(value);
      return;
    }
    debounceTimerRef.current = window.setTimeout(() => commitSearch(value), SEARCH_DEBOUNCE_MS);
  }

  function goToPreviousPage() {
    setSearch((current) =>
      current.pageIndex === 0 ? current : { ...current, pageIndex: current.pageIndex - 1 },
    );
  }

  function goToNextPage() {
    if (!nextCursor) return;
    const expectedQuery = search.query;
    setSearch((current) => {
      if (current.query !== expectedQuery) return current;
      const pageCursors = current.pageCursors.slice(0, current.pageIndex + 1);
      pageCursors[current.pageIndex + 1] = nextCursor;
      return { ...current, pageIndex: current.pageIndex + 1, pageCursors };
    });
  }

  return (
    <section className="space-y-6">
      <div className="space-y-2">
        <h1 className="text-3xl font-semibold">{t("home.title")}</h1>
        <p className="max-w-3xl text-muted-foreground">{t("home.subtitle")}</p>
        <Button asChild variant="secondary" size="sm">
          <Link to="/problems/boj/1000">{t("home.example.boj1000")}</Link>
        </Button>
      </div>
      <div className="flex flex-wrap items-center justify-between gap-3 border-y py-3">
        <div>
          <div className="text-sm font-medium">{t("home.custom.title")}</div>
          <p className="text-sm text-muted-foreground">{t("home.custom.subtitle")}</p>
        </div>
        <Button asChild variant="secondary" size="sm">
          <Link to="/custom-invocation">{t("home.custom.link")}</Link>
        </Button>
      </div>
      {problemTypes.length > 0 && (
        <div className="space-y-3">
          <h2 className="text-lg font-semibold">{t("home.problemTypes")}</h2>
          <div className="grid gap-2 sm:grid-cols-2 lg:grid-cols-3">
            {problemTypes.map((problemType) => (
              <Link
                key={problemType.problemType}
                to={`/${problemType.problemType}`}
                className="flex items-center justify-between rounded-md border bg-card px-4 py-3 text-card-foreground transition-colors hover:border-primary hover:no-underline"
              >
                <span className="min-w-0">
                  <span className="block truncate font-medium">
                    {problemType.label || problemType.problemType}
                  </span>
                  <span className="text-sm text-muted-foreground">
                    {t("home.problemType.count", {
                      count: problemType.total,
                      runnable: problemType.runnable,
                    })}
                  </span>
                </span>
                <ChevronRight className="size-4 shrink-0 text-muted-foreground" />
              </Link>
            ))}
          </div>
        </div>
      )}
      <div className="relative">
        <Search
          aria-hidden="true"
          className="pointer-events-none absolute left-3 top-1/2 size-4 -translate-y-1/2 text-muted-foreground"
        />
        <Input
          type="search"
          className="pl-9"
          placeholder={t("home.search.placeholder")}
          value={inputQuery}
          onChange={(e) => onQueryChange(e.target.value)}
          onKeyDown={(e) => {
            if (e.key === "Enter" && !e.nativeEvent.isComposing) {
              commitSearch(e.currentTarget.value);
            }
          }}
        />
      </div>
      <div className="min-h-lvh space-y-6">
        <PaginationControls
          pageIndex={search.pageIndex}
          shown={problems.length}
          total={totalProblems}
          loading={loading || isSearchPending}
          canPrevious={search.pageIndex > 0}
          canNext={Boolean(nextCursor)}
          onPrevious={goToPreviousPage}
          onNext={goToNextPage}
        />
        {error && <p className="text-sm font-medium text-destructive">{error}</p>}
        {loading ? (
          <div role="status" className="space-y-3">
            <div className="h-1 w-full overflow-hidden rounded-full bg-muted">
              <div className="h-full w-1/3 rounded-full bg-primary animate-loading-bar motion-reduce:w-full motion-reduce:animate-none motion-reduce:opacity-40" />
            </div>
            <p className="text-sm text-muted-foreground">{t("home.state.loading")}</p>
          </div>
        ) : problems.length === 0 ? (
          !error && <p className="text-sm text-muted-foreground">{t("home.state.empty")}</p>
        ) : (
          <ul className="space-y-2">
            {problems.map((p) => (
              <li key={`${p.problemType}/${p.externalId}`}>
                <Link
                  to={problemHref(p)}
                  className="grid grid-cols-[auto_auto_minmax(0,1fr)] items-center gap-2 rounded-md border bg-card p-3 text-card-foreground transition-colors hover:border-primary hover:no-underline sm:grid-cols-[84px_96px_minmax(0,1fr)] sm:p-4"
                >
                  <Badge variant="secondary" className="w-fit lowercase">
                    {p.problemType}
                  </Badge>
                  <span className="font-mono text-sm text-muted-foreground">{p.externalId}</span>
                  <span className="flex min-w-0 items-center justify-between gap-1.5">
                    <span className="min-w-0 truncate font-medium">{p.title ?? t("home.untitled")}</span>
                    <ProblemStatusBadge
                      runnable={p.runnable}
                      hasGenerator={p.hasGenerator}
                      outputOnly={p.outputOnly}
                    />
                  </span>
                </Link>
              </li>
            ))}
          </ul>
        )}
        {problems.length > 0 && (
          <PaginationControls
            pageIndex={search.pageIndex}
            shown={problems.length}
            total={totalProblems}
            loading={loading || isSearchPending}
            canPrevious={search.pageIndex > 0}
            canNext={Boolean(nextCursor)}
            onPrevious={goToPreviousPage}
            onNext={goToNextPage}
          />
        )}
      </div>
    </section>
  );
}

function PaginationControls({
  pageIndex,
  shown,
  total,
  loading,
  canPrevious,
  canNext,
  onPrevious,
  onNext,
}: {
  pageIndex: number;
  shown?: number;
  total?: number | null;
  loading: boolean;
  canPrevious: boolean;
  canNext: boolean;
  onPrevious: () => void;
  onNext: () => void;
}) {
  const { t } = useI18n();
  return (
    <div className="flex flex-col items-start gap-2 sm:flex-row sm:flex-nowrap sm:items-center sm:justify-between sm:gap-3">
      <span className="min-w-0 max-w-full truncate text-sm text-muted-foreground">
        {t("pagination.page", { page: pageIndex + 1 })}
        {shown && shown > 0 && total !== null && total !== undefined
          ? ` · ${t("pagination.shown", { count: shown, total })}`
          : ""}
      </span>
      <div className="flex shrink-0 gap-2">
        <Button
          type="button"
          variant="outline"
          size="sm"
          className="w-24"
          onClick={onPrevious}
          disabled={loading || !canPrevious}
        >
          {t("pagination.previous")}
        </Button>
        <Button
          type="button"
          variant="outline"
          size="sm"
          className="w-24"
          onClick={onNext}
          disabled={loading || !canNext}
        >
          {t("pagination.next")}
        </Button>
      </div>
    </div>
  );
}
