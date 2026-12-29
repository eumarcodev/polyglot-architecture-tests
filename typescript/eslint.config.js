import boundaries from "eslint-plugin-boundaries";
import tseslint from "typescript-eslint";

const layers = ["domain", "application", "infrastructure"];
const anyLayer = { element: { types: layers } };

export default tseslint.config({
  files: ["src/**/*.{ts,mts,cts,tsx}"],
  languageOptions: { parser: tseslint.parser },
  plugins: { boundaries },
  settings: {
    // Without a TypeScript resolver, extensionless imports stay unresolved and are silently ignored.
    "import/resolver": { typescript: true },
    "boundaries/elements": [
      ...layers.map((type) => ({ type, pattern: "src/features/*/" + type, capture: ["feature"] })),
      { type: "shared", pattern: "src/shared" },
      { type: "legacy", pattern: "src/legacy" },
    ],
    "boundaries/files": [
      { category: "legacy-adapter", pattern: "src/features/orders/infrastructure/legacy-pricing-adapter.ts" },
    ],
  },
  rules: {
    "boundaries/no-unknown-files": "error",
    // Policies are evaluated in order and the last match wins.
    "boundaries/dependencies": ["error", {
      default: "allow",
      checkAllOrigins: true,
      policies: [
        {
          from: anyLayer,
          disallow: {
            to: { element: { types: layers, captured: { feature: "!{{ from.element.captured.feature }}" } } },
          },
          message: "[features-are-isolated] a feature only talks to another one through shared",
        },
        {
          from: { element: { type: "shared" } },
          disallow: { to: { element: { types: layers } } },
          message: "[features-are-isolated] shared does not depend on any feature",
        },
        {
          from: { element: { types: [...layers, "shared"] } },
          disallow: { to: { element: { type: "legacy" } } },
          message: "[legacy-only-through-adapter] use the legacy-pricing-adapter",
        },
        {
          from: { file: { categories: "legacy-adapter" } },
          allow: { to: { element: { type: "legacy" } } },
        },
        {
          from: { element: { type: "domain" } },
          disallow: [
            { to: { element: { types: ["application", "infrastructure", "legacy"] } } },
            { to: { module: { origin: ["core", "external"] } } },
          ],
          message: "[domain-is-pure] domain code has no outward, I/O or framework dependencies",
        },
      ],
    }],
  },
});
