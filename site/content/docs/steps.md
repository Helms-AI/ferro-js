# Work in steps

Give a value to a list of formulas, where each one starts from the last answer.

## Build a run

```ferro
namespace shop;

pub fn main() -> u8 {
    let engine: FerroExprVm = ferro_expr_vm_new()
    let guard: GuardedJsRuntime = guarded_js_runtime_init(mut engine, js_sandbox_policy_strict())

    let price: JsTransformPipeline = js_transform_pipeline_new()
    price.add_stage("discount", "val * 0.9")
    price.add_stage("tax", "val * (1 + tax)")
    price.add_stage("round", "ROUND(val)")

    let trace: JsPipeTrace = js_pipeline_run(price, mut guard, mut engine, "199", "{\"tax\":0.2}")
    std.sys.Stdio.write_out(trace.final_value)
    std.sys.Stdio.write_out("\n")
    0u8
}
```

It prints `215`. In each formula, `val` is the value so far. Other values, like `tax`, come from the JSON at the end.

| Step | Starts with | Gives |
|---|---|---|
| `discount` | 199 | 179.1 |
| `tax` | 179.1 | 214.92 |
| `round` | 214.92 | 215 |

## See what each step did

`trace.stages` holds one record for each step that ran: its name, what went in, what came out, how long it took and its error code.

To log the whole run as one line of JSON:

```ferro
std.sys.Stdio.write_out(js_pipe_trace_to_json(trace))
```

## When a step fails

The run stops there. `trace.ok` is `false`, `final_value` is empty, and the last record in `trace.stages` has the error code.

## Rounding adds up

Each step rounds to two decimals before the next one starts. For a long run of small changes, put the whole sum in one formula.
