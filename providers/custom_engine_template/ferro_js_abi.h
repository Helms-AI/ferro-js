/* Ferro JS (@ferro/js-runtime@1) — Minimal 5-Function Native Engine C-ABI.
 *
 * Implement these 5 functions against QuickJS-NG, V8, Hermes, Boa, Deno Core,
 * or Apple JavaScriptCore, then wire your provider via plugger.lock and verify
 * 6/6 conformance with `run_js_runtime_tck`.
 */
#ifndef FERRO_JS_ABI_H
#define FERRO_JS_ABI_H

#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

/* Create a new isolated JS engine context enforcing heap & execution limits. */
void *ferro_js_create(uint64_t max_heap_bytes, uint32_t max_exec_ms);

/* Evaluate UTF-8 `source` with optional JSON `input_json`.
 * Writes JSON-encoded result into `out_buf` and returns 0 on success.
 * On syntax/runtime error, writes diagnostic message into `err_buf` and returns non-zero.
 */
int32_t ferro_js_eval(
    void *handle,
    const char *source,
    const char *input_json,
    char *out_buf,
    uint64_t out_cap,
    char *err_buf,
    uint64_t err_cap
);

/* Reset the isolate to a clean state (zero global state bleed). Returns 0 on success. */
int32_t ferro_js_reset(void *handle);

/* Destroy the isolate and release all native resources. */
void ferro_js_destroy(void *handle);

/* Return a static UTF-8 JSON string describing engine capabilities. */
const char *ferro_js_caps(void);

/* Buffer helpers avoiding host libc symbol collisions across toolchains. */
void *ferro_js_alloc(uint64_t size);
void ferro_js_free(void *p);

#ifdef __cplusplus
}
#endif

#endif /* FERRO_JS_ABI_H */
