# Connect an engine of your own

Write seven functions, and every part of Ferro JS works with your engine.

## The smallest engine

This one gives the same answer to every script. Replace `reply` with a call to your engine.

```ferro
namespace shop;

pub struct FixedEngine {
    pub answer: str,
}

impl FixedEngine {
    fn reply(self) -> JsEvalOutcome {
        JsEvalOutcome.Ok { value_json: self.answer, elapsed_us: 0u64, heap_used_bytes: 0u64 }
    }
}

impl JsEngineProvider for FixedEngine {
    fn capabilities(self) -> JsEngineCapabilities {
        JsEngineCapabilities {
            engine_id: "fixed",
            engine_version: "1.0.0",
            supports_jit: false,
            supports_esm: false,
            supports_heap_limit: false,
            supports_timeout: false,
            supports_bytecode_cache: false,
            zero_binary_overhead: true,
        }
    }
    fn init_isolate(mut self, policy: JsSandboxPolicy) -> Result<bool, str> { Result<bool, str>.Ok(true) }
    fn eval_sandboxed(mut self, req: JsEvalRequest) -> JsEvalOutcome { self.reply() }
    fn call_reducer(mut self, fn_name: str, state_json: str, action_json: str) -> JsEvalOutcome { self.reply() }
    fn eval_formula(mut self, expr: str, row_json: str) -> JsEvalOutcome { self.reply() }
    fn reset_isolate(mut self) -> Result<bool, str> { Result<bool, str>.Ok(true) }
    fn dispose(mut self) {}
}

pub fn main() -> u8 {
    let engine: FixedEngine = FixedEngine { answer: "42" }
    let guard: GuardedJsRuntime = guarded_js_runtime_init(mut engine, js_sandbox_policy_strict())
    let out: JsEvalOutcome = guarded_js_eval_formula(mut guard, mut engine, "one", "qty * price", "{}")
    std.sys.Stdio.write_out(out.value_or("no answer"))
    std.sys.Stdio.write_out("\n")
    0u8
}
```

It prints `42`.

## What each function must do

| Function | Your part |
|---|---|
| `capabilities` | Say what the engine is called and what it can do. Be honest: other code reads this. |
| `init_isolate` | Get ready, and apply the limits in `policy`. |
| `eval_sandboxed` | Run a script. |
| `eval_formula` | Run one formula on one row. |
| `call_reducer` | Work out the next state from a state and an action. |
| `reset_isolate` | Forget everything from earlier scripts. |
| `dispose` | Let go of memory and files. |

The gate runs before your engine. The time and memory limits are your job: Ferro JS passes them to `init_isolate` and doesn’t check them itself.

## Connect an engine written in C

`providers/custom_engine_template` in the [repository](https://github.com/Helms-AI/ferro-js/tree/main/providers/custom_engine_template) has a C header with five functions and a matching Ferro file to start from.

The repository also has connectors for QuickJS-NG and V8. We haven’t built or run either, and the repository calls the V8 one a skeleton.

## Then check it

[Run the six checks](check-engine) before you use the engine.
