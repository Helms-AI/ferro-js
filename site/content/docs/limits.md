# Known limits

What version 0.4.0 can’t do yet. We found these by testing it.

## Apple’s engine has no time limit

The strict rules say 5 milliseconds and 8 MB. The connector for Apple’s engine stores both numbers and uses neither. We ran `while (true) {}`, and it was still running after three seconds, when we stopped it.

Yet the engine reports that it has both limits. Don’t rely on `supports_timeout` or `supports_heap_limit`.

If a script might not end, run your program as a separate process and stop it from outside.

## Long answers are cut short

Apple’s connector returns at most 4 KB. A longer answer loses its end without an error, so the JSON you get may be broken.

## The gate is a text search

It stops some harmless scripts, and a full JavaScript engine can get round it. See [what it can’t stop](guard#what-it-can-t-stop).

## The built-in engine rounds

Every answer has at most two decimals. That suits prices. It doesn’t suit exchange rates or measurements.

## The reducer only counts

`guarded_js_call_reducer` takes the name of a function, and both engines ignore it. They only know a `count` that you can increment, decrement, set or reset. For anything else, use [named actions](actions).

## Two engines are stand-ins

`WebViewJitProvider` and `MockCustomEngineProvider` run the built-in engine. The first also says that it has a just-in-time compiler, and it doesn’t.

## Where it works

| | Mac, Apple silicon | Linux, Intel or AMD | Browser |
|---|---|---|---|
| Built-in engine | Tested | Listed by the project, not tested by us | Tested |
| Apple’s engine | Tested | No | No |

## It has no licence yet

The repository has no licence file. Ask [Helms AI](https://github.com/Helms-AI) before you use it in something you share.
