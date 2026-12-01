# Makefile cheat sheet

The make that comes up in this repo's `Makefile`. `NN` = a day number, `X` = any variable name.

**Patterns that cover most of the list:**
- **A rule is `target: prerequisites` then a recipe.** Make builds the target only if it is missing or older than one of its prerequisites.
- **Recipe lines start with a real TAB**, never spaces. Spaces give `missing separator`.
- **Each recipe line runs in its own fresh shell, starting in the folder you ran `make` from** (`cpp/`). A `cd` on one line is forgotten on the next, so chain with `&&` on one line.
- **`%` only works in a rule's first line.** Inside the recipe, the part it matched is `$*`.
- **Relative paths resolve from the shell's current folder** (wherever the recipe `cd`'d to), never from where the binary or source file lives.
- **When make seems to ignore a change, run `make -n`** and read what it would actually do. Also check the file is saved.

## Automatic variables (only inside a recipe)

| Symbol | Means | In `make day01 2025` |
|---|---|---|
| `%` | the wildcard in a rule's first line | matches `01` in `day%` |
| `$*` | what `%` matched (the stem) | `01` |
| `$@` | the target being built | `day01` |
| `$<` | the first prerequisite | `build/release/2025/bin/day01` |
| `$^` | all prerequisites, space separated | every `.o` in the link rule |

## Variables

| Thing | Example | Does | Remember it |
|---|---|---|---|
| `:=` | `CXX := g++` | sets it once, right now | the normal one. Use it by default |
| `?=` | `DEBUG ?= 0` | sets it only if nothing else already did | a default the command line can override |
| `=` | `X = $(Y)` | re-evaluated every time it is used | lazy. Not used here |
| use | `$(YEAR)` | the variable's value | always `$( )` for names longer than one letter |
| command line | `make day01 DEBUG=1` | overrides the file's value | beats `:=` and `?=` both |
| `$(MAKECMDGOALS)` | `day01 2025` | the words you typed after `make` | how the bare year gets picked up |

## Functions this Makefile uses

| Function | Example | Gives |
|---|---|---|
| `wildcard` | `$(wildcard util/*.cpp)` | the files that match, as a list |
| `patsubst` | `$(patsubst util/%.cpp,$(UTIL_OBJ_DIR)/%.o,$(UTIL_SRC))` | each word rewritten from pattern A to pattern B |
| `filter` | `$(filter 20%,$(MAKECMDGOALS))` | only the words matching the pattern |
| `firstword` | `$(firstword a b c)` | `a` |
| `or` | `$(or $(YEAR_ARG),2026)` | the first argument that is not empty |
| `if` | `$(if $(X),yes,no)` | `yes` if `X` is non-empty, else `no` |

## Rules and recipes

| Thing | Example | Does | Remember it |
|---|---|---|---|
| explicit rule | `clean:` | builds one named target | |
| pattern rule | `day%: $(BIN_DIR)/day%` | one rule for every `dayNN` | `%` must mean the same thing on both sides |
| order-only prereq | `... \| $(BIN_DIR)` | must exist first, but its timestamp is ignored | for folders: a new file in a folder changes its time |
| `@` | `@echo "Usage:"` | runs the line without printing it first | quiet lines |
| `:` | `@:` | the shell's do-nothing command | a rule that exists but does nothing |
| `.PHONY` | `.PHONY: all help clean` | "not a file, always run it" | needed when a file or folder has that name (`cpp/2025/`) |
| `.SECONDARY:` | | keep built-in-between files (`.o`, binaries) | otherwise make deletes intermediates |
| `-include` | `-include $(wildcard ... *.d)` | pastes those files in, no error if missing | how header changes trigger rebuilds |
| `ifeq` | `ifeq ($(DEBUG), 1)` ... `else` ... `endif` | picks settings when make reads the file | the switch pattern behind `DEBUG=1` |

`-MMD -MP` in `CXXFLAGS` make g++ write a `.d` file per object listing the headers it used. `-include` reads them back, so editing `util/io.h` rebuilds everything that includes it.

## Running make

| Command | Does |
|---|---|
| `make day01` | build and run day01 for the default year (2026) |
| `make day01 2025` | same, for 2025 |
| `make day01 DEBUG=1` | debug build (`-g -O0`), separate `build/debug/` tree |
| `make -n day01 2025` | **dry run**: print every command, run none |
| `make clean` | delete `build/` |
| `make` | runs the first rule, here `all`, which prints help |

## What `make day01 2025` does, step by step

```
aoc/                                  <- recipe cd's here, so input paths start from aoc/
├── input/2025/day01.txt
└── cpp/                              <- make starts here
    ├── Makefile
    ├── 2025/day01.cpp
    └── build/release/2025/bin/day01
```

1. `day%` matches `day01`, so `%` = `01`. `2025` hits the do-nothing rule and sets `YEAR`.
2. Needs `build/release/2025/bin/day01` -> needs `obj/day01.o` plus the util `.o` files -> needs `2025/day01.cpp`. Make rebuilds only what is out of date.
3. Recipe: `cd .. && ./cpp/build/release/2025/bin/day01 input/2025/day01.txt`. The last word is `argv[1]` in the program.

## Errors you will meet

| Message | Usually means |
|---|---|
| `No rule to make target 'day05'` | no `<YEAR>/day05.cpp` for that year (check which year it picked) |
| `missing separator` | recipe line indented with spaces, not a TAB |
| `'2025' is up to date` | a goal shares its name with a file or folder and is not `.PHONY` |
| `Nothing to be done for ...` | target already newer than everything it depends on |
