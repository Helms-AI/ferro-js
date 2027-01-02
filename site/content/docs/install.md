# Install Ferro JS

Copy the library into a Ferro project with one command.

## Add it to a project

Run this in the folder that holds your `package.ferro`:

```sh
mkdir -p src/ferro_js && curl -fsSL https://github.com/Helms-AI/ferro-js/archive/refs/tags/v0.4.0.tar.gz | tar -xz --strip-components=3 -C src/ferro_js ferro-js-0.4.0/src/js
```

It adds nine files to `src/ferro_js`. Commit them with your own code. Ferro compiles everything under `src`, so you have nothing to import.

`ferro pkg add` doesn’t work for version 0.4.0, because the repository has no `package.ferro` that describes a package.

## Start a new project

```sh
ferro new shop && cd shop && mkdir -p src/ferro_js && curl -fsSL https://github.com/Helms-AI/ferro-js/archive/refs/tags/v0.4.0.tar.gz | tar -xz --strip-components=3 -C src/ferro_js ferro-js-0.4.0/src/js
```

Then [run your first formula](first-formula).

## Move to a newer version

Delete `src/ferro_js`, change both version numbers in the command and run it again. Read the changes in Git before you commit.

## Get Ferro

You need Ferro 0.5.2. On a Mac with Apple silicon:

```sh
mkdir -p ~/.local/bin && curl -fsSL https://github.com/Helms-AI/ferro/releases/download/v0.5.2/ferro-v0.5.2-macos-arm64.tar.gz | tar -xz -C ~/.local/bin ferro ferro-pkg && ~/.local/bin/ferro --version
```

On Linux with an Intel or AMD processor:

```sh
mkdir -p ~/.local/bin && curl -fsSL https://github.com/Helms-AI/ferro/releases/download/v0.5.2/ferro-v0.5.2-linux-x86_64.tar.gz | tar -xz -C ~/.local/bin ferro ferro-pkg && ~/.local/bin/ferro --version
```

The last line of the reply is the version. If your shell can’t find `ferro` later, add `~/.local/bin` to your `PATH`.
