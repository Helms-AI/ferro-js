# QuickJS-NG Provider (`@ferro/js-runtime@1`)

Drop-in ES2023 JavaScript engine adapter for **Linux, Windows, macOS, and Edge** workloads using `QuickJS-NG` with hard memory caps (`JS_SetMemoryLimit`) and monotonic interrupt timeouts (`JS_SetInterruptHandler`).

## Build & Verify

```sh
cc -O2 -c providers/quickjs_ng/quickjs_shim.c -I/path/to/quickjs-ng/include -o /tmp/ferro_quickjs_shim.o
ar rcs /tmp/libferro_quickjs_shim.a /tmp/ferro_quickjs_shim.o
ferro build --plugger providers/quickjs_ng/plugger.lock your_app.ferro -o /tmp/app
```

Validate 6/6 conformance by passing `quickjs_ng_provider_new()` to `run_js_runtime_tck`.
