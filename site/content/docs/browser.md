# Run it in a browser

The formula box on the front page is Ferro JS itself, compiled to WebAssembly. Here is how.

## What the page loads

[formula.wasm](/wasm/formula.wasm) is 16 KB. It holds the gate and the built-in engine, and it needs nothing else from the page.

## Build it

Start a project with four of the library’s files. Ferro 0.5.2 can’t compile all nine for the browser at once:

```sh
ferro new formula && cd formula && mkdir -p src/ferro_js && curl -fsSL https://github.com/Helms-AI/ferro-js/archive/refs/tags/v0.4.0.tar.gz | tar -xz --strip-components=3 -C src/ferro_js ferro-js-0.4.0/src/js/{version,contract,runtime,providers_builtin}.ferro
```

Replace `src/main.ferro` with one function that takes a formula and a row, and returns the answer:

```ferro
namespace jsrt;

@noinline
pub fn answer(formula: str, row: str) -> str {
    let engine: FerroExprVm = ferro_expr_vm_new()
    let guard: GuardedJsRuntime = guarded_js_runtime_init(mut engine, js_sandbox_policy_strict())
    let out: JsEvalOutcome = guarded_js_eval_formula(mut guard, mut engine, "page", formula, row)
    if out.is_ok() { out.value_or("") } else { out.err_code() }
}

fn main() {}
```

The page’s own version is `ferro/formula.ferro` in the source of this site. It returns JSON with the message and the place of the mistake.

Compile it, and link it with `wasm-ld` from LLVM:

```sh
ferro build . --target wasm32 -o formula.o
wasm-ld --no-entry --export=answer --gc-sections --strip-all -o formula.wasm formula.o
```

## Call it from a page

A text goes in as three numbers: its address, its length and its capacity. The answer is written to an address you choose. `src/engine.ts` in the source of this site does this in 50 lines.

The program never frees memory. This page makes a new copy of it for each formula, which takes less than a millisecond.

Only the built-in engine works this way. Apple’s engine needs a Mac.
