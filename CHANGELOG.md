# Changelog

All notable changes to `Helms-AI/ferro-js` will be documented in this file.
Format follows [Keep a Changelog](https://keepachangelog.com/en/1.1.0/) and [Semantic Versioning](https://semver.org/).

## [Unreleased]

## [0.5.0] - 2027-01-02

- This library is checked, tested and released with `ferro-kit` and the shared pipeline, like every other Ferro repository.
## [0.4.0] - 2026-12-30
### Added
- **Zero-Vtable Pluggable JS Engine Contract (`@ferro/js-runtime@1`, `src/js/contract.ferro`):** Strictly typed `JsEngineProvider` trait, `JsEngineCapabilities`, fail-closed `JsSandboxPolicy` (`8 MB` heap, `5 ms` exec, `64 KB` script cap, `allow_eval: false`, `allow_host_bridge: false`), `JsEvalRequest`, and `JsEvalOutcome`.
- **Capability-Sandboxed Guarded Runtime (`src/js/runtime.ferro`):** Fail-closed `GuardedJsRuntime` with `JsDeadLetterSink` and `JsMetricsTap`, blocking empty/oversized payloads and ambient escapes (`require(`, `process.env`, `child_process`, `fs.`, `fetch(`, `XMLHttpRequest`, `import(`, `eval(`, `Function(`) with `E_JS_DENIED_API`.
- **Executable 6-Check Conformance TCK & 1,000-Row Batch Benchmark (`src/js/tck.ferro`):** Generic `run_js_runtime_tck<E: JsEngineProvider>` and `run_datagrid_formula_batch<E: JsEngineProvider>` verifying expression evaluation, DataGrid formulas, pure MVU/GenUI reducers, syntax error trapping, sandbox enforcement, and isolate reset.
- **Built-In Pure-Ferro Providers (`src/js/providers_builtin.ferro`):** Zero-dependency `FerroExprVm` recursive-descent evaluator (arithmetic, comparisons, ternary `cond ? a : b`, `SUM`/`MIN`/`MAX`/`ROUND`/`ABS`/`IF`/`clamp`, JSON row lookups, pure reducer — sub-microsecond latency, WASM32-safe), `WebViewJitProvider` (SHA-256-signed `@ferro/ui-bridge@1` envelopes), and `MockCustomEngineProvider`.
- **Native Engine Providers (`providers/`):** Live Apple `JavaScriptCore.framework` FTL JIT provider (`providers/jsc_macos/`, `0 KB` embedded engine overhead), drop-in `QuickJS-NG` (`providers/quickjs_ng/`) and `V8` (`providers/v8_embed/`) C-ABI adapters, plus `providers/custom_engine_template/` (`ferro_js_abi.h`).
- **Multi-Engine Reactive Evaluator, Action Registry, Time-Travel Store & Transform Pipeline (`src/js/reactive.ferro`, `src/js/actions.ferro`, `src/js/store.ferro`, `src/js/pipeline.ferro`):** Generic `eval_reactive_binding`/`eval_reactive_batch`, `JsActionRegistry`, bounded `JsStateStore` time-travel undo/redo reducer with fail-closed rollback on denied actions, and `JsTransformPipeline` with fail-closed stage short-circuiting.
- **Interactive Studio `JS Engines` Fragment & Multi-Engine Demos (`examples/js_playground/`, `examples/multi_engine_demo/`):** Zero-edit compile-time engine swapping via `plugger.*.lock` (`FerroExprVm` ↔ Apple `JavaScriptCore-FTL`), `--compare-engines`, `--bench --json`, `--mode reactive-bench`, `--mode actions-demo`, `--mode store-demo`, `--mode pipeline-demo`, and zero-`<script>` canonical `--ui-*` themed `--mode fragment` with 18/18 TDD tests passing.

## [0.1.0] - 2026-12-29
### Added
- Initial pure-Ferro `@ferro/js-runtime@1` pluggable JS engine repository scaffolding with GitFlow, Rulebook `ferro-hub`, and centralized CI.
