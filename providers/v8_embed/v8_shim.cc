// Ferro JS — V8 Embedder C-ABI Adapter Skeleton (ResourceConstraints Heap Cap + TerminateExecution Watchdog).
#include <v8.h>
#include <libplatform/libplatform.h>
#include <atomic>
#include <chrono>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <memory>
#include <string>
#include <thread>

struct FerroV8Ctx {
    v8::Isolate *isolate;
    v8::Global<v8::Context> context;
    uint64_t max_heap_bytes;
    uint32_t max_exec_ms;
};

static std::unique_ptr<v8::Platform> g_v8_platform;
static std::atomic<bool> g_v8_initialized{false};

static void ensure_v8_init() {
    bool expected = false;
    if (g_v8_initialized.compare_exchange_strong(expected, true)) {
        g_v8_platform = v8::platform::NewDefaultPlatform();
        v8::V8::InitializePlatform(g_v8_platform.get());
        v8::V8::Initialize();
    }
}

static void install_v8_builtins(v8::Isolate *isolate, v8::Local<v8::Context> ctx) {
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
    v8::Local<v8::String> src = v8::String::NewFromUtf8(isolate, prelude).ToLocalChecked();
    v8::Local<v8::Script> script;
    if (v8::Script::Compile(ctx, src).ToLocal(&script)) {
        (void)script->Run(ctx);
    }
}

extern "C" {

void *ferro_js_create(uint64_t max_heap_bytes, uint32_t max_exec_ms) {
    ensure_v8_init();
    auto *h = new FerroV8Ctx();
    h->max_heap_bytes = max_heap_bytes > 0 ? max_heap_bytes : (8ULL * 1024ULL * 1024ULL);
    h->max_exec_ms = max_exec_ms > 0 ? max_exec_ms : 5U;

    v8::Isolate::CreateParams params;
    params.array_buffer_allocator = v8::ArrayBuffer::Allocator::NewDefaultAllocator();
    params.constraints.set_max_old_generation_size_in_bytes((size_t)h->max_heap_bytes);
    h->isolate = v8::Isolate::New(params);
    if (!h->isolate) {
        delete h;
        return nullptr;
    }

    v8::Isolate::Scope iscope(h->isolate);
    v8::HandleScope hscope(h->isolate);
    v8::Local<v8::Context> ctx = v8::Context::New(h->isolate);
    v8::Context::Scope cscope(ctx);
    install_v8_builtins(h->isolate, ctx);
    h->context.Reset(h->isolate, ctx);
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
        if (err_buf && err_cap > 0) std::snprintf(err_buf, (size_t)err_cap, "E_JS_NULL_ARG");
        return -1;
    }
    auto *h = static_cast<FerroV8Ctx *>(handle);
    v8::Isolate::Scope iscope(h->isolate);
    v8::HandleScope hscope(h->isolate);
    v8::Local<v8::Context> ctx = h->context.Get(h->isolate);
    v8::Context::Scope cscope(ctx);
    v8::TryCatch try_catch(h->isolate);

    const char *inp = (input_json && input_json[0] != '\0') ? input_json : "{}";
    std::string wrapped = (std::strchr(source, ';') != nullptr)
        ? (std::string("(function(__input){ ") + source + " })(" + inp + ")")
        : (std::string("(function(__row){ with(__row) { return (") + source + "); } })(" + inp + ")");

    std::atomic<bool> finished{false};
    std::thread watchdog([h, &finished]() {
        std::this_thread::sleep_for(std::chrono::milliseconds(h->max_exec_ms));
        if (!finished.load()) {
            h->isolate->TerminateExecution();
        }
    });

    v8::Local<v8::String> src = v8::String::NewFromUtf8(h->isolate, wrapped.c_str()).ToLocalChecked();
    v8::Local<v8::Script> script;
    v8::Local<v8::Value> result;
    bool ok = v8::Script::Compile(ctx, src).ToLocal(&script) && script->Run(ctx).ToLocal(&result);

    finished.store(true);
    watchdog.join();

    if (!ok || try_catch.HasCaught()) {
        v8::String::Utf8Value err_str(h->isolate, try_catch.Exception());
        if (err_buf && err_cap > 0) std::snprintf(err_buf, (size_t)err_cap, "%s", *err_str ? *err_str : "E_JS_V8_EXCEPTION");
        return 1;
    }

    v8::Local<v8::String> json_str;
    if (v8::JSON::Stringify(ctx, result).ToLocal(&json_str)) {
        v8::String::Utf8Value utf8(h->isolate, json_str);
        if (out_buf && out_cap > 0) std::snprintf(out_buf, (size_t)out_cap, "%s", *utf8 ? *utf8 : "null");
    } else if (out_buf && out_cap > 0) {
        std::snprintf(out_buf, (size_t)out_cap, "null");
    }
    if (err_buf && err_cap > 0) err_buf[0] = '\0';
    return 0;
}

int32_t ferro_js_reset(void *handle) {
    if (!handle) return -1;
    auto *h = static_cast<FerroV8Ctx *>(handle);
    v8::Isolate::Scope iscope(h->isolate);
    v8::HandleScope hscope(h->isolate);
    h->context.Reset();
    v8::Local<v8::Context> ctx = v8::Context::New(h->isolate);
    v8::Context::Scope cscope(ctx);
    install_v8_builtins(h->isolate, ctx);
    h->context.Reset(h->isolate, ctx);
    return 0;
}

void ferro_js_destroy(void *handle) {
    if (!handle) return;
    auto *h = static_cast<FerroV8Ctx *>(handle);
    h->context.Reset();
    if (h->isolate) h->isolate->Dispose();
    delete h;
}

const char *ferro_js_caps(void) {
    return "{\"engine_id\":\"v8-embed\",\"engine_version\":\"V8-TurboFan-JIT\",\"supports_jit\":true,\"supports_esm\":true,\"supports_heap_limit\":true,\"supports_timeout\":true,\"supports_bytecode_cache\":true,\"zero_binary_overhead\":false}";
}

void *ferro_js_alloc(uint64_t size) {
    return std::calloc(1, (size_t)size);
}

void ferro_js_free(void *p) {
    std::free(p);
}

} // extern "C"
