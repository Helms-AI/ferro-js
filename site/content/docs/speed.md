# Speed

How fast each engine is, and how to measure it on your own machine.

## What we measured

One formula for each of 1,000 rows, on an Apple M5 Max in January 2027, with Ferro JS 0.4.0. We ran it three times.

| Engine | 1,000 rows | One row |
|---|---|---|
| Built in | 0.29 to 0.32 ms | About 0.3 µs |
| Apple’s | 1.56 to 1.70 ms | About 1.6 µs |

For one-line formulas, the time goes on passing each row to the engine. Apple’s engine has more to do there. A long script that does a lot of work may turn out the other way, and we haven’t measured one.

## Measure it yourself

```sh
curl -fsSL https://github.com/Helms-AI/ferro-js/archive/refs/tags/v0.4.0.tar.gz | tar -xz && cd ferro-js-0.4.0 && ferro build --plugger examples/multi_engine_demo/plugger.expr_vm.lock examples/multi_engine_demo/main.ferro -o bench && ./bench --bench --json
```

Look for `batch_1000_us` in the reply. It is the time for 1,000 rows, in millionths of a second. The entry to read is `ferro-expr-vm`.

## See it as a page

The same program writes its results as a web page:

```sh
./bench --mode html > engines.html
```

<img src="../../shots/demo.avif" width="1100" height="900" alt="The demo page. A table lists four engines with their checks and times. Below it are a formula with its answer, and a counter." loading="lazy">

This picture shows the version built with Apple’s engine. The page has no scripts of its own, so its buttons do nothing when you open it as a file. Two of its four engines are [stand-ins](limits#two-engines-are-stand-ins), and [the heap limit it reports for Apple’s engine isn’t applied](limits#apple-s-engine-has-no-time-limit).

## Time your own formulas

Each answer carries its own time, in millionths of a second:

```ferro
let took: u64 = total.elapsed_us()
```

Most formulas take less than one, so you’ll often see `0`. `guard.metrics` adds them up: `eval_count`, `denied_count` and `total_us`.
