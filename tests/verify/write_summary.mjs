import fs from "node:fs";

let title = "Problem Verification";
let annotateErrors = false;
let reportPath = "";

for (let i = 2; i < process.argv.length; i += 1) {
  const arg = process.argv[i];
  if (arg === "--title" && i + 1 < process.argv.length) {
    title = process.argv[++i];
  } else if (arg === "--annotate-errors") {
    annotateErrors = true;
  } else if (!arg.startsWith("-") && !reportPath) {
    reportPath = arg;
  } else {
    console.error("usage: node tests/verify/write_summary.mjs [--title <heading>] [--annotate-errors] <report.json>");
    process.exit(2);
  }
}

if (!reportPath) {
  console.error("usage: node tests/verify/write_summary.mjs [--title <heading>] [--annotate-errors] <report.json>");
  process.exit(2);
}

const raw = fs.readFileSync(reportPath, "utf8");
const parsed = JSON.parse(raw);
const reports = Array.isArray(parsed) ? parsed : [parsed];

const ok = reports.filter((report) => !report.hasErrorFinding).length;
const failed = reports.filter((report) => report.hasErrorFinding).length;
const totalFindings = reports.reduce((sum, report) => sum + (report.findings?.length ?? 0), 0);

const lines = [
  `## ${title}`,
  "",
  `Verified ${reports.length} problem${reports.length === 1 ? "" : "s"}: ${ok} succeeded, ${failed} failed.`,
  "",
  "| Problem | Status | Samples | Findings |",
  "| --- | --- | ---: | ---: |",
];

const groupedFindings = new Map();
for (const report of reports) {
  const problem = normalizeProblemPath(report);
  const status = report.hasErrorFinding ? "failed" : "ok";
  lines.push(`| ${escapeMarkdown(problem)} | ${status} | ${report.sampledCasesCount ?? 0} | ${report.findings?.length ?? 0} |`);

  for (const finding of report.findings ?? []) {
    const diag = extractSanitizerDiagnostic(finding.stderr);
    const key = [
      problem,
      finding.severity ?? "",
      finding.stage ?? "",
      finding.filename ?? "",
      finding.message ?? "",
      normalizeDiagnosticKey(diag, finding.stderr),
    ].join("\0");
    const existing = groupedFindings.get(key);
    if (existing) {
      existing.count += 1;
    } else {
      groupedFindings.set(key, { problem, finding, diag, count: 1 });
    }
  }
}

const annotations = [];
if (totalFindings > 0) {
  lines.push("", "### Findings", "");
  for (const entry of groupedFindings.values()) {
    const { problem, finding, diag, count } = entry;
    const location = finding.filename || "(problem)";
    const inputCtx = formatInputContext(finding);
    const countSuffix = count > 1 ? ` (+${count - 1} more)` : "";
    const diagSuffix = diag ? ` — \`${escapeMarkdown(diag).replaceAll("`", "'")}\`` : "";
    lines.push(
      `- **${escapeMarkdown(problem)}** ${finding.severity}/${finding.stage} ${escapeMarkdown(location)}${inputCtx}: ${escapeMarkdown(finding.message)}${countSuffix}${diagSuffix}`,
    );

    if (annotateErrors && finding.severity === "error") {
      const targetFile = resolveFindingFile(problem, finding, diag);
      const lineNo = targetFile ? extractLineNumber(finding.stderr) : null;
      const msg = `${problem} ${finding.stage} ${location}${inputCtx}: ${finding.message}${countSuffix}${diag ? ` — ${diag}` : ""}`;
      const props = [];
      if (targetFile) props.push(`file=${escapeCommandProperty(targetFile)}`);
      if (lineNo !== null) props.push(`line=${lineNo}`);
      const propPrefix = props.length > 0 ? ` ${props.join(",")}` : "";
      annotations.push(`::error${propPrefix}::${escapeCommandData(msg)}`);
    }
  }
}

const markdown = `${lines.join("\n")}\n`;
console.log(markdown);

if (annotateErrors && annotations.length > 0) {
  const MAX_ANNOTATIONS = 9;
  for (const line of annotations.slice(0, MAX_ANNOTATIONS)) {
    console.log(line);
  }
  if (annotations.length > MAX_ANNOTATIONS) {
    console.log(
      `::error::${annotations.length - MAX_ANNOTATIONS} additional finding group(s) omitted from annotations; see the Job Summary.`,
    );
  }
}

const summaryPath = process.env.GITHUB_STEP_SUMMARY;
if (summaryPath) {
  fs.appendFileSync(summaryPath, markdown);
}

function normalizeProblemPath(report) {
  const rawPath = report.problemPath ?? `${report.problemType ?? ""}/${report.externalId ?? ""}`;
  return String(rawPath).replace(/^(?:\.\.\/)+/, "");
}

function formatInputContext(finding) {
  const parts = [];
  if (finding.inputFilename) parts.push(`input=${finding.inputFilename}`);
  if (finding.seed !== undefined) parts.push(`seed=${finding.seed}`);
  return parts.length > 0 ? ` (${parts.join(" ")})` : "";
}

function resolveFindingFile(problem, finding, diag) {
  if (!problem.startsWith("testcase/")) return "";
  if (finding.stage === "validator") return `${problem}/validator.cpp`;
  if (finding.stage === "checker" || (diag && String(finding.message ?? "").includes("rejected by checker"))) {
    return `${problem}/checker.cpp`;
  }
  if (finding.filename && !finding.filename.includes("/")) return `${problem}/${finding.filename}`;
  return "";
}

function extractSanitizerDiagnostic(stderr) {
  if (!stderr) return "";
  const rawLines = String(stderr)
    .split(/\r?\n/)
    .map((line) => line.trim())
    .filter(Boolean);
  const match = rawLines.find((line) =>
    /ERROR:\s*AddressSanitizer:|runtime error:|Assertion|UndefinedBehaviorSanitizer:/.test(line),
  );
  if (!match) return "";
  return match.length > 200 ? `${match.slice(0, 200)}...` : match;
}

function normalizeDiagnosticKey(diag, stderr) {
  const lineNo = extractLineNumber(stderr);
  const linePrefix = lineNo !== null ? `L${lineNo}|` : "";
  if (diag.includes("runtime error:")) {
    const idx = diag.indexOf("runtime error:");
    const prefix = diag.slice(0, idx + "runtime error:".length);
    const rest = diag
      .slice(idx + "runtime error:".length)
      .replace(/0x[0-9a-fA-F]+/g, "0xADDR")
      .replace(/-?\d+/g, "<N>");
    return `${linePrefix}${prefix}${rest}`;
  }
  return `${linePrefix}${diag.replace(/==\d+==/g, "==PID==").replace(/0x[0-9a-fA-F]+/g, "0xADDR")}`;
}

function extractLineNumber(stderr) {
  if (!stderr) return null;
  const match = String(stderr).match(/Main\.(?:cpp|c):(\d+)/);
  return match ? Number(match[1]) : null;
}

function escapeMarkdown(value) {
  return String(value).replaceAll("|", "\\|").replaceAll("\n", " ");
}

function escapeCommandData(value) {
  return String(value).replaceAll("%", "%25").replaceAll("\r", "%0D").replaceAll("\n", "%0A");
}

function escapeCommandProperty(value) {
  return escapeCommandData(value).replaceAll(":", "%3A").replaceAll(",", "%2C");
}
