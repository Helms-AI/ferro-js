# Ferro JS (`@ferro/js-runtime@1`)

Pluggable, zero-vtable, capability-sandboxed JavaScript engine runtime for the Ferro ecosystem. Swap or plug in any engine (Pure-Ferro Expression VM, Apple `JavaScriptCore.framework` JIT, `QuickJS-NG`, `V8`, `Hermes`, `Boa`, or WebView JIT Bridge) at compile time via `plugger.lock` and verify conformance with `run_js_runtime_tck`.

## Architecture

- **`src/js/contract.ferro`**: Zero-vtable `JsEngineProvider` trait, `JsEngineCapabilities`, fail-closed `JsSandboxPolicy` (`8 MB`, `5 ms`, `64 KB`, `allow_eval: false`, `allow_host_bridge: false`), `JsEvalRequest`, and `JsEvalOutcome`.
- **`src/js/runtime.ferro`**: `GuardedJsRuntime`, `JsDeadLetterSink`, `JsMetricsTap`, and `js_sandbox_check` blocking empty/oversized scripts and ambient escapes (`require(`, `process.env`, `child_process`, `fs.`, `fetch(`, `XMLHttpRequest`, `import(`, `eval(`, `Function(`) with `E_JS_DENIED_API`.
- **`src/js/tck.ferro`**: Executable 6-check conformance TCK (`run_js_runtime_tck<E: JsEngineProvider>`).
- **`src/js/providers_builtin.ferro`**: 100% pure-Ferro swappable providers (`FerroExprVm`, `WebViewJitProvider`, `MockCustomEngineProvider`) — compiles on macOS, Linux, Windows, and WASM32.
- **`providers/jsc_macos/`**: Live Apple `JavaScriptCore.framework` FTL JIT provider (`0 KB` embedded engine overhead on macOS).
- **`providers/custom_engine_template/`**: 5-function C-ABI (`ferro_js_abi.h`) + ~50-line Ferro provider skeleton for plugging in QuickJS-NG, V8, Hermes, Boa, or Deno Core.
- **`examples/js_playground/`**: Standalone CLI (`--tck --json`, `--formula`, `--eval`).
- **`examples/multi_engine_demo/`**: Zero-edit compile-time engine swapping via `plugger.expr_vm.lock`, `plugger.jsc_macos.lock`, and `plugger.custom.lock` plus `--compare-engines` (`--json` / `--mode html`).

## Quick Verification

```sh
ferro check --json .
CI=true ferro test .
```
