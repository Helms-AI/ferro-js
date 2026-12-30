# V8 Embedder Provider (`@ferro/js-runtime@1`)

Drop-in V8 TurboFan JIT adapter for **macOS, Linux, and Windows** with `v8::ResourceConstraints` heap limits and `isolate->TerminateExecution()` watchdog timeouts.

## Build & Verify

```sh
c++ -std=c++20 -O2 -c providers/v8_embed/v8_shim.cc -I/path/to/v8/include -o /tmp/ferro_v8_shim.o
ar rcs /tmp/libferro_v8_shim.a /tmp/ferro_v8_shim.o
ferro build --plugger providers/v8_embed/plugger.lock your_app.ferro -o /tmp/app
```

Validate 6/6 conformance by passing `v8_embed_provider_new()` to `run_js_runtime_tck`.
