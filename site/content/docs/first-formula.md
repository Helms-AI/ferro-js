# Your first formula

Run one formula on one row of data, and print the answer.

## Write the program

[Install Ferro JS](install) in a project called `shop`. Then replace `src/main.ferro` with this:

```ferro
namespace shop;

pub fn main() -> u8 {
    let engine: FerroExprVm = ferro_expr_vm_new()
    let guard: GuardedJsRuntime = guarded_js_runtime_init(mut engine, js_sandbox_policy_strict())

    let row: str = "{\"qty\":4,\"price\":2.5}"
    let total: JsEvalOutcome = guarded_js_eval_formula(mut guard, mut engine, "order-1", "qty * price", row)

    std.sys.Stdio.write_out(total.value_or("no answer"))
    std.sys.Stdio.write_out("\n")
    0u8
}
```

Run it:

```sh
ferro run .
```

It prints `10`. The tool on the front page runs the same formula in the same engine:

<img src="../../shots/answer.avif" width="1440" height="900" alt="The formula tool on the front page. The formula is qty * price, with qty 4 and price 2.5. The gate is open, and the machine’s screen shows the answer, 10." loading="lazy">

## What each part does

| Part | What it does |
|---|---|
| `ferro_expr_vm_new()` | Makes the built-in engine. |
| `guarded_js_runtime_init(…)` | Puts the gate in front of it, with the strict rules. |
| `"order-1"` | Your own reference. The log uses it if the gate refuses the formula. |
| `"qty * price"` | The formula. |
| `row` | The values it can read, as JSON. |
| `value_or("no answer")` | The answer, or your own text if there is none. |

Always call the `guarded_` functions. If you call the engine yourself, nothing checks the script first.

## When it goes wrong

A mistake in a formula never stops your program. Ask the outcome what happened:

```ferro
if !total.is_ok() {
    std.sys.Stdio.write_out(total.err_code())
    std.sys.Stdio.write_out(total.err_message())
}
```

[Every error and its cause](errors) lists the codes.
