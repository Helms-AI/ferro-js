# Every error and its cause

An error never stops your program. You get a code, a message and a place in the script.

## Refused at the gate

The engine never sees these scripts. On the front page, the worker keeps the gate shut and the lamps turn red:

<img src="../../shots/refused.avif" width="1440" height="900" alt="The formula tool after fetch(price). The gate is closed and lit red, the worker holds up a hand, and the screen says Refused." loading="lazy">

| Code | Cause | What to do |
|---|---|---|
| `E_JS_DENIED_API` | The script contains a blocked word. The message names it. | Remove the word. See [the full list](guard#what-it-looks-for). |
| `E_JS_EMPTY_SOURCE` | The script is empty, or only spaces. | Ask for a formula. |
| `E_JS_SCRIPT_TOO_LARGE` | The script is longer than 64 KB. | Shorten it, or [raise the limit](guard#change-the-rules). |

## Stopped in the built-in engine

| Code | Cause | Example |
|---|---|---|
| `E_JS_SYNTAX` | The engine can’t read the formula. | `qty *` |
| `E_JS_REF_ERROR` | The row has no number with that name. | `qty * cost` |
| `E_JS_DIV_ZERO` | Something is divided by zero. | `1 / 0` |
| `E_JS_UNKNOWN_FN` | No function has that name. | `count(1)` |
| `E_JS_ARITY` | A function has too many or too few values. | `ROUND(1, 2)` |

## From Apple’s engine

`E_JS_JSC_EXCEPTION` holds the message JavaScript gave, such as `TypeError: undefined is not an object (evaluating 'qty.nope.x')`.

## Show a person where it went wrong

The outcome holds a line and a column. This prints both:

```ferro
match total {
    .Ok { value_json, elapsed_us: _, heap_used_bytes: _ } => { std.sys.Stdio.write_out(value_json) },
    .Err { code: _, message, line: _, col } => {
        std.sys.Stdio.write_out(message)
        std.sys.Stdio.write_out(" at character ")
        std.sys.Stdio.write_out(col.to_u64().to_str())
    },
}
```

In the built-in engine the line is always 1. The gate always says line 1, character 1.
