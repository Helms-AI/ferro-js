# The gate, and what it can’t stop

The gate reads each script before the engine does. It helps, but it isn’t a wall.

## What it looks for

It refuses a script that contains any of these:

`require(`, `import(`, `fetch(`, `eval(`, `Function(`, `fs.`, `process.env`, `child_process`, `XMLHttpRequest`

It also refuses an empty script, and one longer than 64 KB.

## Read the log

Each refusal goes in a list, with the reference you gave:

```ferro
namespace shop;

pub fn main() -> u8 {
    let engine: FerroExprVm = ferro_expr_vm_new()
    let guard: GuardedJsRuntime = guarded_js_runtime_init(mut engine, js_sandbox_policy_strict())
    guarded_js_eval_formula(mut guard, mut engine, "invoice-31", "fetch(price)", "{}")

    let refusal: JsDeadLetterEntry = guard.dead_letters.entries[0u64]
    std.sys.Stdio.write_out(refusal.corr_id)
    std.sys.Stdio.write_out(": ")
    std.sys.Stdio.write_out(refusal.reason)
    std.sys.Stdio.write_out("\n")
    0u8
}
```

It prints `invoice-31: forbidden ambient API: fetch(`.

The list grows until you call `guard.dead_letters.clear()`. For a summary as JSON, call `guarded_js_status_json(guard, engine)`.

## Change the rules

Write your own policy instead of `js_sandbox_policy_strict()`:

```ferro
namespace shop;

pub fn main() -> u8 {
    let short: JsSandboxPolicy = JsSandboxPolicy {
        max_heap_bytes: 8388608u64,
        max_exec_ms: 5u32,
        max_script_bytes: 20u64,
        allow_eval: false,
        allow_host_bridge: false,
    }
    let engine: FerroExprVm = ferro_expr_vm_new()
    let guard: GuardedJsRuntime = guarded_js_runtime_init(mut engine, short)
    let total: JsEvalOutcome = guarded_js_eval_formula(mut guard, mut engine, "long", "1 + 2 + 3 + 4 + 5 + 6 + 7", "{}")
    std.sys.Stdio.write_out(total.err_code())
    std.sys.Stdio.write_out("\n")
    0u8
}
```

It prints `E_JS_SCRIPT_TOO_LARGE`.

`allow_eval: true` lets `eval(` and `Function(` through. No other rule changes the word list, and nothing reads `allow_host_bridge` yet.

## What it can’t stop

The gate searches for text. It doesn’t understand JavaScript. That has two effects.

**It refuses some harmless scripts.** `prefs.price` contains `fs.`, so the gate stops it. A comment that mentions `fetch(` stops a script too.

**A full JavaScript engine can get round it.** We ran these in Apple’s engine, and the gate let both through:

```js
globalThis["ev" + "al"]("1+1")
eval ("2+2")
```

Both ran. They could do little harm there, because Apple’s engine on its own has no files and no network. But [it doesn’t stop a script that never ends](limits#apple-s-engine-has-no-time-limit).

## Who you can trust with what

| Who writes the scripts | Use |
|---|---|
| Anyone | The built-in engine. Its language has no files, no network, no loops and no text. |
| You or your team | Either engine. |
| Strangers, in full JavaScript | Neither. Run it in a separate process that you can stop. |
