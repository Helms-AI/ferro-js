// Live macOS Apple JavaScriptCore.framework FTL JIT smoke test for Ferro JS C-ABI shim.
#include <assert.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>
#include <time.h>

void *ferro_js_create(uint64_t max_heap_bytes, uint32_t max_exec_ms);
int32_t ferro_js_eval(void *handle, const char *source, const char *input_json, char *out_buf, uint64_t out_cap, char *err_buf, uint64_t err_cap);
int32_t ferro_js_reset(void *handle);
void ferro_js_destroy(void *handle);
const char *ferro_js_caps(void);

static uint64_t now_ns(void) {
    struct timespec ts;
    clock_gettime(CLOCK_MONOTONIC, &ts);
    return (uint64_t)ts.tv_sec * 1000000000ULL + (uint64_t)ts.tv_nsec;
}

int main(void) {
    char out[4096];
    char err[1024];

    const char *caps = ferro_js_caps();
    assert(strstr(caps, "jsc-macos-jit") != NULL);

    void *ctx = ferro_js_create(8388608ULL, 5U);
    assert(ctx != NULL);

    // 1. Live ES2024 execution (arrow functions + Array.from + arithmetic)
    assert(ferro_js_eval(ctx, "Array.from([1, 2, 3], x => x * 2).reduce((a, b) => a + b, 0)", "{}", out, sizeof(out), err, sizeof(err)) == 0);
    assert(strcmp(out, "12") == 0);

    // 2. Basic TCK check 1: 1 + 2 * 3 == 7
    assert(ferro_js_eval(ctx, "1 + 2 * 3", "{}", out, sizeof(out), err, sizeof(err)) == 0);
    assert(strcmp(out, "7") == 0);

    // 3. DataGrid formula with discount: qty * price * (100 - discount) / 100
    uint64_t t0 = now_ns();
    assert(ferro_js_eval(ctx, "qty * price * (100 - discount) / 100", "{\"qty\":12,\"price\":15,\"discount\":10}", out, sizeof(out), err, sizeof(err)) == 0);
    uint64_t dt_us = (now_ns() - t0) / 1000ULL;
    assert(strcmp(out, "162") == 0);

    // 4. Pure GenUI reducer: increment counter
    const char *reducer_src = "const s = __input.state; const a = __input.action; return a.type === 'increment' ? { count: s.count + 1 } : s;";
    assert(ferro_js_eval(ctx, reducer_src, "{\"state\":{\"count\":1},\"action\":{\"type\":\"increment\"}}", out, sizeof(out), err, sizeof(err)) == 0);
    assert(strcmp(out, "{\"count\":2}") == 0);

    // 5. Syntax error trapping (returns non-zero, never crashes)
    assert(ferro_js_eval(ctx, "1 + * 3", "{}", out, sizeof(out), err, sizeof(err)) != 0);
    assert(strlen(err) > 0);

    // 6. Isolate reset / zero state bleed
    assert(ferro_js_eval(ctx, "globalThis.__leaked = 999; return globalThis.__leaked;", "{}", out, sizeof(out), err, sizeof(err)) == 0);
    assert(strcmp(out, "999") == 0);
    assert(ferro_js_reset(ctx) == 0);
    assert(ferro_js_eval(ctx, "typeof globalThis.__leaked", "{}", out, sizeof(out), err, sizeof(err)) == 0);
    assert(strcmp(out, "\"undefined\"") == 0);

    ferro_js_destroy(ctx);
    printf("{\"schema_version\":1,\"engine_id\":\"jsc-macos-jit\",\"tck_passed\":6,\"tck_failed\":0,\"ok\":true,\"formula_eval_us\":%llu}\n", (unsigned long long)dt_us);
    return 0;
}
