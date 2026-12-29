# Ferro JS (`@ferro/js-runtime@1`)

Pluggable, zero-vtable, capability-sandboxed JavaScript engine runtime for the Ferro ecosystem. Swap or plug in any engine (Pure-Ferro Expression VM, Apple `JavaScriptCore.framework` JIT, `QuickJS-NG`, `V8`, `Hermes`, `Boa`, or WebView JIT Bridge) at compile time via `plugger.lock` and verify conformance with `run_js_runtime_tck`.

## Architecture

- **`src/js/contract.ferro`**: Zero-vtable `JsEngineProvider` trait, `JsEngineCapabilities`, fail-closed `JsSandboxPolicy` (`8 MB`, `5 ms`, `64 KB`, `allow_eval: false`, `allow_host_bridge: false`), `JsEvalRequest`, and `JsEvalOutcome`.
- **`src/js/runtime.ferro`**: `GuardedJsRuntime`, `JsDeadLetterSink`, `JsMetricsTap`, and `js_sandbox_check` blocking empty/oversized scripts and ambient escapes (`require(`, `process.env`, `child_process`, `fs.`, `fetch(`, `XMLHttpRequest`, `import(`, `eval(`, `Function(`) with `E_JS_DENIED_API`.
- **`src/js/tck.ferro`**: Executable 6-check conformance TCK (`run_js_runtime_tck<E: JsEngineProvider>`) and 1,000-row DataGrid formula batch benchmark (`run_datagrid_formula_batch<E: JsEngineProvider>`).
- **`src/js/providers_builtin.ferro`**: 100% pure-Ferro swappable providers (`FerroExprVm`, `WebViewJitProvider`, `MockCustomEngineProvider`) — compiles on macOS, Linux, Windows, and WASM32.
- **`providers/jsc_macos/`**: Live Apple `JavaScriptCore.framework` FTL JIT provider (`0 KB` embedded engine overhead on macOS).
- **`providers/quickjs_ng/`**: Drop-in `QuickJS-NG` C-ABI adapter with `JS_SetMemoryLimit` + monotonic interrupt timeout handler for Linux/Windows/Edge embedding.
- **`providers/v8_embed/`**: Drop-in `V8` C-ABI adapter skeleton with `v8::ResourceConstraints` heap cap + `TerminateExecution` watchdog.
- **`providers/custom_engine_template/`**: 5-function C-ABI (`ferro_js_abi.h`) + ~50-line Ferro provider skeleton for bringing any JS engine.
- **`examples/js_playground/`**: Standalone CLI (`--tck --json`, `--formula`, `--eval`).
- **`examples/multi_engine_demo/`**: Zero-edit compile-time engine swapping via `plugger.expr_vm.lock`, `plugger.jsc_macos.lock`, and `plugger.custom.lock` plus `--compare-engines`, `--bench --json`, `--mode html`, and composable `--mode fragment`.

## Quick Verification

```sh
ferro check --json .
CI=true ferro test .
```

## Live Apple `JavaScriptCore.framework` Swap (macOS)

Archive the tiny macOS JSC shim once, then compile `examples/multi_engine_demo/main.ferro` with zero source edits against either `FerroExprVm` or live Apple `JavaScriptCore.framework` FTL JIT:

```sh
clang -O2 -c providers/jsc_macos/jsc_shim.c -o /tmp/ferro_jsc_shim.o
ar rcs /tmp/libferro_jsc_shim.a /tmp/ferro_jsc_shim.o

# 1. Pure-Ferro Expression VM
ferro build --plugger examples/multi_engine_demo/plugger.expr_vm.lock examples/multi_engine_demo/main.ferro -o /tmp/demo_expr
/tmp/demo_expr --bench --json

# 2. Live Apple JavaScriptCore.framework FTL JIT (identical main.ferro!)
ferro build --plugger examples/multi_engine_demo/plugger.jsc_macos.lock examples/multi_engine_demo/main.ferro -o /tmp/demo_jsc
/tmp/demo_jsc --compare-engines
/tmp/demo_jsc --bench --json
/tmp/demo_jsc --mode fragment
```
