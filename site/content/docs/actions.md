# Named actions and undo

Keep one value, change it only through actions you name, and step back when you need to.

## A basket you can undo

```ferro
namespace shop;

pub fn main() -> u8 {
    let engine: FerroExprVm = ferro_expr_vm_new()
    let guard: GuardedJsRuntime = guarded_js_runtime_init(mut engine, js_sandbox_policy_strict())

    let actions: JsActionRegistry = js_action_registry_new()
    actions.register("add", "state + qty", "Put loaves in the basket")
    actions.register("clear", "0", "Empty the basket")

    let basket: JsStateStore = js_state_store_new("0", 50u64)
    js_store_dispatch(mut basket, mut guard, mut engine, actions, "add", "{\"qty\":3}")
    js_store_dispatch(mut basket, mut guard, mut engine, actions, "add", "{\"qty\":2}")
    std.sys.Stdio.write_out(basket.current())

    basket.undo()
    std.sys.Stdio.write_out(" then ")
    std.sys.Stdio.write_out(basket.current())
    std.sys.Stdio.write_out("\n")
    0u8
}
```

It prints `5 then 3`. In each formula, `state` is the value now. Other values come from the JSON you send with the action.

## Undo and redo

| Call | What it does |
|---|---|
| `basket.undo()` | Goes back one change. Answers `false` if there is none. |
| `basket.redo()` | Goes forward again. |
| `basket.can_undo()`, `basket.can_redo()` | Say whether a button should be active. |
| `basket.snapshot_json()` | Gives the value and its whole history as JSON. |

The store keeps the last 50 values here, because we asked for `50u64`. A new change after an undo clears what you could redo.

## When an action fails

The value stays as it was. `js_store_dispatch` returns an outcome with an `error_code`:

- `E_JS_UNKNOWN_ACTION` means that no action has that name.
- Any other code comes from the formula. See [every error](errors).

If you register the same name twice, the second formula replaces the first.

## Actions without a store

Use `js_action_dispatch` to run a named formula and keep nothing:

```ferro
let outcome: JsActionOutcome = js_action_dispatch(actions, mut guard, mut engine, "clear", "{}")
```
