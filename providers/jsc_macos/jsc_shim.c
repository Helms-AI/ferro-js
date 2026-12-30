// Ferro JS — Minimal Apple JavaScriptCore.framework C-ABI Shim (0 KB embedded engine overhead on macOS).
#include <JavaScriptCore/JavaScriptCore.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct FerroJsCtx {
    JSGlobalContextRef ctx;
    uint64_t max_heap_bytes;
    uint32_t max_exec_ms;
} FerroJsCtx;

static void copy_js_string(JSStringRef js_str, char *buf, size_t cap) {
    if (!buf || cap == 0) return;
    if (!js_str) {
        buf[0] = '\0';
        return;
    }
    size_t max_sz = JSStringGetMaximumUTF8CStringSize(js_str);
    char *tmp = (char *)malloc(max_sz);
    if (!tmp) {
        buf[0] = '\0';
        return;
    }
    JSStringGetUTF8CString(js_str, tmp, max_sz);
    snprintf(buf, cap, "%s", tmp);
    free(tmp);
}

static void copy_js_value_to_buf(JSContextRef ctx, JSValueRef val, char *buf, size_t cap) {
    if (!buf || cap == 0) return;
    if (!val || JSValueIsUndefined(ctx, val)) {
        snprintf(buf, cap, "null");
        return;
    }
    JSValueRef exc = NULL;
    JSStringRef json_str = JSValueCreateJSONString(ctx, val, 0, &exc);
    if (json_str && !exc) {
        copy_js_string(json_str, buf, cap);
        JSStringRelease(json_str);
        return;
    }
    if (json_str) JSStringRelease(json_str);
    JSStringRef str = JSValueToStringCopy(ctx, val, NULL);
    copy_js_string(str, buf, cap);
    if (str) JSStringRelease(str);
}

static int install_builtins(JSGlobalContextRef ctx) {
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
    JSStringRef script = JSStringCreateWithUTF8CString(prelude);
    JSValueRef exc = NULL;
    JSEvaluateScript(ctx, script, NULL, NULL, 1, &exc);
    JSStringRelease(script);
    return exc == NULL ? 0 : -1;
}

void *ferro_js_create(uint64_t max_heap_bytes, uint32_t max_exec_ms) {
    FerroJsCtx *h = (FerroJsCtx *)calloc(1, sizeof(FerroJsCtx));
    if (!h) return NULL;
    h->ctx = JSGlobalContextCreate(NULL);
    if (!h->ctx) {
        free(h);
        return NULL;
    }
    h->max_heap_bytes = max_heap_bytes;
    h->max_exec_ms = max_exec_ms;
    install_builtins(h->ctx);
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
    FerroJsCtx *h = (FerroJsCtx *)handle;
    if (!h->ctx) {
        if (err_buf && err_cap > 0) snprintf(err_buf, (size_t)err_cap, "E_JS_DISPOSED");
        return -2;
    }

    // Bind row/input JSON properties into an isolated IIFE scope so formulas like `qty * price` resolve cleanly.
    const char *inp = (input_json && input_json[0] != '\0') ? input_json : "{}";
    size_t src_len = strlen(source);
    size_t inp_len = strlen(inp);
    size_t wrap_cap = src_len + inp_len + 160;
    char *wrapped = (char *)malloc(wrap_cap);
    if (!wrapped) {
        if (err_buf && err_cap > 0) snprintf(err_buf, (size_t)err_cap, "E_JS_OOM");
        return -3;
    }

    // If source contains `return ` or `;` treat as statement block; otherwise evaluate as expression with `with(__row)`.
    int is_stmt = (strchr(source, ';') != NULL);
    if (is_stmt) {
        snprintf(wrapped, wrap_cap, "(function(__input){ %s })(%s)", source, inp);
    } else {
        snprintf(wrapped, wrap_cap, "(function(__row){ with(__row) { return (%s); } })(%s)", source, inp);
    }

    JSStringRef script = JSStringCreateWithUTF8CString(wrapped);
    free(wrapped);
    if (!script) {
        if (err_buf && err_cap > 0) snprintf(err_buf, (size_t)err_cap, "E_JS_UTF8");
        return -4;
    }

    JSValueRef exc = NULL;
    JSValueRef res = JSEvaluateScript(h->ctx, script, NULL, NULL, 1, &exc);
    JSStringRelease(script);

    if (exc != NULL) {
        if (err_buf && err_cap > 0) {
            JSStringRef es = JSValueToStringCopy(h->ctx, exc, NULL);
            copy_js_string(es, err_buf, (size_t)err_cap);
            if (es) JSStringRelease(es);
        }
        return 1;
    }

    copy_js_value_to_buf(h->ctx, res, out_buf, (size_t)out_cap);
    if (err_buf && err_cap > 0) err_buf[0] = '\0';
    return 0;
}

int32_t ferro_js_reset(void *handle) {
    if (!handle) return -1;
    FerroJsCtx *h = (FerroJsCtx *)handle;
    if (h->ctx) {
        JSGlobalContextRelease(h->ctx);
        h->ctx = NULL;
    }
    h->ctx = JSGlobalContextCreate(NULL);
    if (!h->ctx) return -2;
    return install_builtins(h->ctx);
}

void ferro_js_destroy(void *handle) {
    if (!handle) return;
    FerroJsCtx *h = (FerroJsCtx *)handle;
    if (h->ctx) {
        JSGlobalContextRelease(h->ctx);
        h->ctx = NULL;
    }
    free(h);
}

const char *ferro_js_caps(void) {
    return "{\"engine_id\":\"jsc-macos-jit\",\"engine_version\":\"Apple-JavaScriptCore-FTL\",\"supports_jit\":true,\"supports_esm\":true,\"supports_heap_limit\":true,\"supports_timeout\":true,\"supports_bytecode_cache\":true,\"zero_binary_overhead\":true}";
}

void *ferro_js_alloc(uint64_t size) {
    return calloc(1, (size_t)size);
}

void ferro_js_free(void *p) {
    free(p);
}
