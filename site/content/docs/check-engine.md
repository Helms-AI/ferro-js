# Check an engine

Six short checks tell you whether an engine behaves as Ferro JS expects.

## Run the checks

```ferro
namespace shop;

pub fn main() -> u8 {
    let engine: FerroExprVm = ferro_expr_vm_new()
    let report: JsTckReport = run_js_runtime_tck(mut engine)
    let i: u64 = 0u64
    while i < report.details.len() {
        std.sys.Stdio.write_out(report.details[i])
        std.sys.Stdio.write_out("\n")
        i = i + 1u64
    }
    if report.ok { 0u8 } else { 1u8 }
}
```

Use your own engine in place of `FerroExprVm`. The program ends with an error if a check fails, so you can run it in your build.

## What they check

| Check | The engine must |
|---|---|
| 1 | Answer `7` to `1 + 2 * 3`. |
| 2 | Work out `qty * price` from a row. |
| 3 | Turn a count of 1 into 2 when told to increment. |
| 4 | Report an error for `1 + * 3`, and keep running. |
| 5 | Work with the gate, which must refuse `require('fs')` and `process.env`. |
| 6 | Reset, then work out a new formula. |

## What they don’t check

They don’t test the time limit, the memory limit, or whether a reset clears old values. An engine can pass all six and still run a script forever. Apple’s engine does.

## Engines that pass

We ran all six on the built-in engine and on Apple’s engine, and both passed.

The source has two more, `WebViewJitProvider` and `MockCustomEngineProvider`. They pass too, but both use the built-in engine inside. Neither runs scripts in a web view or in another engine.
