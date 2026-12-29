---
description: "Repository scope, pluggable JS engine boundaries, and verification gates for Helms-AI/ferro-js."
mode: always
priority: 50
---

# Repo Scope: `Helms-AI/ferro-js` (Pluggable JavaScript Engine Runtime)

- **Owns:** Zero-vtable `@ferro/js-runtime@1` contract (`JsEngineProvider`), capability-sandboxed `GuardedJsRuntime<E>` (`JsSandboxPolicy`, `JsGuardChain`, `JsDeadLetterSink`, `JsMetricsTap`), executable conformance TCK (`run_js_runtime_tck`), built-in pure-Ferro `FerroExprVm` provider, native Apple `JavaScriptCore` JIT provider (`providers/jsc_macos/`), WebView signed-bridge JIT provider, and custom-engine C-ABI adapter template (`providers/custom_engine_template/`) so developers can plug in V8, QuickJS-NG, Hermes, Boa, or any custom JS engine via `plugger.lock`.
- **Excludes:** Zero compiler/runtime code (`Helms-AI/ferro`), zero core UI shell/forms (`Helms-AI/ferro-ui`), zero chart rendering (`Helms-AI/ferro-charts`). Isolate any native engine FFI strictly under `providers/` or `templates/`; keep `src/` and `tests/` 100% pure `.ferro`.
- **Naming:** Abstraction- and domain-driven naming only — zero `gof`/`eip` names anywhere.
- **Verification:** `node .rules/sync.mjs --check`, `ferro check --json .`, `CI=true ferro test .`, and `run_js_runtime_tck` 100% PASS across every provider.
