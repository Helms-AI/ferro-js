// Ferro JS — QuickJS-NG Drop-In C-ABI Adapter (Linux / Windows / Edge / macOS).
// Implements ferro_js_abi.h with JS_SetMemoryLimit + monotonic interrupt timeout handler.
#include <quickjs.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

typedef struct FerroQjsCtx {
    JSRuntime *rt;
    JSContext *ctx;
    uint64_t max_heap_bytes;
    uint32_t max_exec_ms;
    uint64_t deadline_ns;
} FerroQjsCtx;

static uint64_t qjs_now_ns(void) {
    struct timespec ts;
    clock_gettime(CLOCK_MONOTONIC, &ts);
    return (uint64_t)ts.tv_sec * 1000000000ULL + (uint64_t)ts.tv_nsec;
}

static int qjs_interrupt_handler(JSRuntime *rt, void *opaque) {
    (void)rt;
    FerroQjsCtx *h = (FerroQjsCtx *)opaque;
    if (!h || h->deadline_ns == 0) return 0;
    return qjs_now_ns() > h->deadline_ns ? 1 : 0;
}

static int qjs_install_builtins(JSContext *ctx) {
    const char *prelude =
        "function SUM() { let s = 0; for (let i = 0; i < arguments.length; i++) s += arguments[i]; return s; }\n"
        "function MIN() { return Math.min.apply(null, arguments); }\n"
        "function MAX() { return Math.max.apply(null, arguments); }\n"
        "function ROUND(x) { return Math.round(x); }\n"
        "function ABS(x) { return Math.abs(x); }\n"
        "function IF(c, a, b) { return c ? a : b; }\n"
        "function min() { return Math.min.apply(null, arguments); }\n"
        "function max() { return Math.max.apply(null, arguments); }\n"
        "function clamp(x, lo, hi) { return Math.min(Math.max(x, lo), hi); }\n"
        "function CLAMP(x, lo, hi) { return Math.min(Math.max(x, lo), hi); }\n";
    JSValue val = JS_Eval(ctx, prelude, strlen(prelude), "<prelude>", JS_EVAL_TYPE_GLOBAL);
    int is_err = JS_IsException(val);
    JS_FreeValue(ctx, val);
    return is_err ? -1 : 0;
}

void *ferro_js_create(uint64_t max_heap_bytes, uint32_t max_exec_ms) {
    FerroQjsCtx *h = (FerroQjsCtx *)calloc(1, sizeof(FerroQjsCtx));
    if (!h) return NULL;
    h->rt = JS_NewRuntime();
    if (!h->rt) {
        free(h);
        return NULL;
    }
    h->max_heap_bytes = max_heap_bytes > 0 ? max_heap_bytes : (8ULL * 1024ULL * 1024ULL);
    h->max_exec_ms = max_exec_ms > 0 ? max_exec_ms : 5U;
    JS_SetMemoryLimit(h->rt, (size_t)h->max_heap_bytes);
    JS_SetInterruptHandler(h->rt, qjs_interrupt_handler, h);
    h->ctx = JS_NewContext(h->rt);
    if (!h->ctx) {
        JS_FreeRuntime(h->rt);
        free(h);
        return NULL;
    }
    qjs_install_builtins(h->ctx);
    return (void *)h;
}

int32_t ferro_js_eval(
    void *handle,
    const char *source,
    const char *input_json,
    char *out_buf,
    uint64_t out_cap,
    char *err_buf,
    uint64_t err_cap
) {
    if (!handle || !source) {
        if (err_buf && err_cap > 0) snprintf(err_buf, (size_t)err_cap, "E_JS_NULL_ARG");
        return -1;
    }
    FerroQjsCtx *h = (FerroQjsCtx *)handle;
    if (!h->ctx) {
        if (err_buf && err_cap > 0) snprintf(err_buf, (size_t)err_cap, "E_JS_DISPOSED");
        return -2;
    }

    const char *inp = (input_json && input_json[0] != '\0') ? input_json : "{}";
    size_t wrap_cap = strlen(source) + strlen(inp) + 160;
    char *wrapped = (char *)malloc(wrap_cap);
    if (!wrapped) {
        if (err_buf && err_cap > 0) snprintf(err_buf, (size_t)err_cap, "E_JS_OOM");
        return -3;
    }
    int is_stmt = (strchr(source, ';') != NULL);
    if (is_stmt) {
        snprintf(wrapped, wrap_cap, "(function(__input){ %s })(%s)", source, inp);
    } else {
        snprintf(wrapped, wrap_cap, "(function(__row){ with(__row) { return (%s); } })(%s)", source, inp);
    }

    h->deadline_ns = qjs_now_ns() + (uint64_t)h->max_exec_ms * 1000000ULL;
    JSValue val = JS_Eval(h->ctx, wrapped, strlen(wrapped), "<ferro-eval>", JS_EVAL_TYPE_GLOBAL);
    h->deadline_ns = 0;
    free(wrapped);

    if (JS_IsException(val)) {
        JSValue exc = JS_GetException(h->ctx);
        const char *msg = JS_ToCString(h->ctx, exc);
        if (err_buf && err_cap > 0) snprintf(err_buf, (size_t)err_cap, "%s", msg ? msg : "E_JS_QJS_EXCEPTION");
        if (msg) JS_FreeCString(h->ctx, msg);
        JS_FreeValue(h->ctx, exc);
        JS_FreeValue(h->ctx, val);
        return 1;
    }

    JSValue json_val = JS_JSONStringify(h->ctx, val, JS_UNDEFINED, JS_UNDEFINED);
    const char *str = JS_ToCString(h->ctx, JS_IsException(json_val) ? val : json_val);
    if (out_buf && out_cap > 0) snprintf(out_buf, (size_t)out_cap, "%s", str ? str : "null");
    if (str) JS_FreeCString(h->ctx, str);
    JS_FreeValue(h->ctx, json_val);
    JS_FreeValue(h->ctx, val);
    if (err_buf && err_cap > 0) err_buf[0] = '\0';
    return 0;
}

int32_t ferro_js_reset(void *handle) {
    if (!handle) return -1;
    FerroQjsCtx *h = (FerroQjsCtx *)handle;
    if (h->ctx) {
        JS_FreeContext(h->ctx);
        h->ctx = NULL;
    }
    h->ctx = JS_NewContext(h->rt);
    if (!h->ctx) return -2;
    return qjs_install_builtins(h->ctx);
}

void ferro_js_destroy(void *handle) {
    if (!handle) return;
    FerroQjsCtx *h = (FerroQjsCtx *)handle;
    if (h->ctx) JS_FreeContext(h->ctx);
    if (h->rt) JS_FreeRuntime(h->rt);
    free(h);
}

const char *ferro_js_caps(void) {
    return "{\"engine_id\":\"quickjs-ng\",\"engine_version\":\"QuickJS-NG-ES2023\",\"supports_jit\":false,\"supports_esm\":true,\"supports_heap_limit\":true,\"supports_timeout\":true,\"supports_bytecode_cache\":true,\"zero_binary_overhead\":false}";
}

void *ferro_js_alloc(uint64_t size) {
    return calloc(1, (size_t)size);
}

void ferro_js_free(void *p) {
    free(p);
}
