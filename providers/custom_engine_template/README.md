# Bring-Your-Own JS Engine Template (`@ferro/js-runtime@1`)

Plug **QuickJS-NG**, **V8**, **Hermes**, **Boa**, **Deno Core**, or any custom JavaScript engine into Ferro in ~50 lines of code with zero vtables and compile-time selection via `plugger.lock`.

## Steps

1. **Implement the 5-function C ABI (`ferro_js_abi.h`):**
   - `ferro_js_create(max_heap_bytes, max_exec_ms)` — create an isolated engine context/runtime.
   - `ferro_js_eval(handle, source, input_json, out_buf, out_cap, err_buf, err_cap)` — evaluate UTF-8 JS, write JSON result to `out_buf` (return `0`) or exception text to `err_buf` (return non-zero).
   - `ferro_js_reset(handle)` — recreate/clear global state so zero state bleeds across calls.
   - `ferro_js_destroy(handle)` — release all native resources.
   - `ferro_js_caps()` — return static JSON capabilities string.

2. **Compile your shim into a static archive (e.g. `libferro_quickjs.a`):**
   ```sh
   cc -O2 -c my_quickjs_shim.c -I/path/to/quickjs -o my_quickjs_shim.o
   ar rcs libferro_quickjs.a my_quickjs_shim.o
   ```

3. **Bind via `plugger.lock`:**
   Point your target's `sources` at `provider_skeleton.ferro` (or your customized provider) and add your static library to `link_flags` (for example `["-lferro_quickjs", "-lquickjs"]` or `["-lv8"]`).

4. **Prove 6/6 Conformance with `run_js_runtime_tck`:**
   ```ferro
   let eng: CustomNativeJsProvider = custom_native_js_new("quickjs-ng", "0.9.0")
   let rep: JsTckReport = run_js_runtime_tck(mut eng)
   assert rep.ok && rep.passed == 6u64
   ```
