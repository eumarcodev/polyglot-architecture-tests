// Reads ESLint's JSON report. A parse error or any other rule is a broken check, not an architecture violation.
import { readFileSync } from "node:fs";

const architectureRules = ["boundaries/dependencies", "boundaries/no-unknown-files"];
const errors = JSON.parse(readFileSync(0, "utf8")).flatMap((file) =>
  file.messages.filter(({ severity }) => severity === 2).map((error) => ({ ...error, path: file.filePath })),
);
const unexpected = errors.filter(({ ruleId }) => !architectureRules.includes(ruleId));

for (const { path, line, message, ruleId } of unexpected.length ? unexpected : errors) {
  console.log(`${path}:${line} ${unexpected.length ? "UNEXPECTED " : ""}${message} (${ruleId})`);
}
process.exitCode = errors.length ? 1 : 0;
