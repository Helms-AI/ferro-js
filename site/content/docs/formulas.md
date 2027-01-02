# Formula reference

Everything the built-in engine understands, with answers we ran.

The answers below use a row with `qty` 4 and `price` 2.5.

## Signs

| Write | To | Example | Answer |
|---|---|---|---|
| `+` `-` `*` `/` | Work out a sum | `(qty + 1) * price` | `12.5` |
| `%` | Get what is left after dividing | `7 % 4` | `3` |
| `>` `<` `>=` `<=` `==` `!=` | Compare two numbers | `5 != 4` | `1` |
| `? :` | Choose between two values | `qty > 3 ? 9 : 12` | `9` |
| `( )` | Work this out first | `(2 + 3) * 4` | `20` |

A comparison answers `1` for yes and `0` for no. `true` and `false` mean the same two numbers.

## Functions

| Write | To get | Example | Answer |
|---|---|---|---|
| `SUM(a, b, …)` | The total | `SUM(4, 5, 6)` | `15` |
| `MIN(a, b, …)` or `min` | The smallest | `MIN(3, 1)` | `1` |
| `MAX(a, b, …)` or `max` | The largest | `MAX(qty, 8)` | `8` |
| `ROUND(a)` | The nearest whole number | `ROUND(4.8)` | `5` |
| `ABS(a)` | The number without its minus sign | `ABS(-4)` | `4` |
| `clamp(a, low, high)` or `CLAMP` | The number, kept between two limits | `clamp(140, 0, 100)` | `100` |
| `IF(test, a, b)` | `a` if the test is true, or else `b` | `IF(qty > 9, 1, 2)` | `2` |

Apart from the pairs shown, names must match exactly: `SUM` works and `sum` doesn’t.

## Values from the row

Use the names in your JSON. Each value must be a number, or `true` or `false`. A number in quotation marks doesn’t count, so `{"qty":"4"}` gives `E_JS_REF_ERROR`.

## Know these three things

**Answers have at most two decimals.** `10 / 3` is `3.33`. When you work in [steps](steps), each step rounds.

**`IF` works out both choices.** `IF(qty > 3, price, 1 / 0)` fails with `E_JS_DIV_ZERO`, even though the test picks `price`. The `? :` form does the same.

**Names are found anywhere in the JSON.** With `{"order":{"qty":9}}`, the formula `qty * 2` is `18`. Keep the row flat, so that no name appears twice.

## What it doesn’t understand

Text, lists, `&&`, `||`, `!`, `**`, `let`, loops, `Math` and your own functions. Numbers like `.5` and `1e3` need writing out as `0.5` and `1000`. If you need any of these, [use Apple’s engine](apple-engine).
