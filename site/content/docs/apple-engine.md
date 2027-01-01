# Use Apple’s engine

Run full JavaScript on a Mac, with the engine that macOS already has.

You need a Mac with Apple silicon, and Apple’s command line tools. If `clang --version` fails, run `xcode-select --install`.

## Set it up

Start a project, and get the whole repository this time:

```sh
ferro new orders && cd orders && curl -fsSL https://github.com/Helms-AI/ferro-js/archive/refs/tags/v0.4.0.tar.gz | tar -xz && mv ferro-js-0.4.0 ferro-js
```

Build the small piece that connects Ferro to Apple’s engine:

```sh
clang -O2 -c ferro-js/providers/jsc_macos/jsc_shim.c -o shim.o && ar rcs libferro_jsc_shim.a shim.o
```

Save this as `apple.lock`. It tells Ferro which files belong to the program:

```json
{
  "schema_version": 1,
  "contract": "@ferro/js-runtime@1",
  "provider": "jsc-macos-jit",
  "targets": {
    "macos-arm64": {
      "sources": [
        "ferro-js/src/js/version.ferro",
        "ferro-js/src/js/contract.ferro",
        "ferro-js/src/js/runtime.ferro",
        "ferro-js/src/js/providers_builtin.ferro",
        "ferro-js/providers/jsc_macos/provider.ferro"
      ],
      "link_flags": ["-framework", "JavaScriptCore", "-L.", "-lferro_jsc_shim"]
    }
  }
}
```

## Run a script

Replace `src/main.ferro` with this:

```ferro
namespace orders;

pub fn main() -> u8 {
    let engine: JscMacosProvider = jsc_macos_provider_new()
    let guard: GuardedJsRuntime = guarded_js_runtime_init(mut engine, js_sandbox_policy_strict())
    let out: JsEvalOutcome = guarded_js_eval(mut guard, mut engine, JsEvalRequest {
        corr_id: "orders-1",
        module_id: "orders",
        source: "orders.filter(o => o.paid).map(o => o.total)",
        input_json: "{\"orders\":[{\"paid\":true,\"total\":12},{\"paid\":false,\"total\":8},{\"paid\":true,\"total\":30}]}",
    })
    std.sys.Stdio.write_out(out.value_or(out.err_message()))
    std.sys.Stdio.write_out("\n")
    0u8
}
```

```sh
ferro build --plugger apple.lock src/main.ferro -o orders && ./orders
```

It prints `[12,30]`.

## Write longer scripts

A script with a semicolon in it runs as a block. Two things change: you end it with `return`, and you read the row through `__input`.

```js
let total = 0;
for (const order of __input.orders) total += order.total;
return total;
```

A script keeps nothing for the next one, unless it writes to `globalThis`. Call `guarded_js_reset` to clear that too.

## Answers that differ

Change the engine and most sums stay the same. These don’t:

| Script | Built in | Apple |
|---|---|---|
| `10 / 3` | `3.33` | `3.3333333333333335` |
| `0.1 + 0.2` | `0.3` | `0.30000000000000004` |
| `qty > 3` | `1` | `true` |
| `IF(qty > 3, 1, 1 / 0)` | `E_JS_DIV_ZERO` | `1` |

Test your own formulas on both engines before you change.

## Before you ship it

Read [the limits of this engine](limits#apple-s-engine-has-no-time-limit). The most important one is that it doesn’t stop a script that never ends.
