---
name: aoc-review
description: Style review of one of Kolter's Advent of Code solutions (C++ in cpp/<YEAR>/dayNN.cpp), feedback only, no spoilers, no fixes. Use when he says "review my aoc solution", "what do you think of the code", "does this look good", "check it again" after an edit, or asks for an aoc review.
---

# AoC solution review

Kolter solves these himself. The review checks convention and readability; it never solves, hints, or rewrites. `aoc/CLAUDE.md` is the authority and wins over anything here.

## Hard limits

- **Never edit his code** (`cpp/<YEAR>/`, `cpp/util/`), and never show a rewritten version of his lines. If he asks "how do I do X", teach the language feature with a generic example using neutral names (never names that shadow std functions, e.g. `copy`), and let him apply it.
- **No puzzle logic.** Do not judge whether the answer is right or suggest an algorithm. Exception: when he asks you to check his output against an example, you may run it and describe what his code does on that input, including an internal inconsistency, but not which reading of the puzzle is right.
- **Performance only when it changes the result** (overflow, won't finish).

## Steps

1. **Read prior notes first.** `.claude/notes/*review*.md`: anything marked KEPT or DROPPED with "do not re-raise" stays closed. Repeats of an open earlier finding are labelled "repeat from the dayNN review".
2. **Run the mechanical checks** from `cpp/`:
   - `g++ -std=c++20 -I. -Wall -Wextra -Wpedantic -Wshadow -Wconversion -Wsign-conversion -fsyntax-only <YEAR>/dayNN.cpp` (his Makefile uses only `-Wall -Wextra`; say which warnings his default build would not show)
   - the same strict build again with `-DDEBUG`: `#ifdef DEBUG` code is invisible to the normal build and goes stale on refactors
   - trailing whitespace (`grep -nE ' +$'`), lines over 100 chars, final newline
   - `make NN [YEAR] test` (e.g. `make 03 test`; the `dayNN` goal form was dropped 2026-12-03) and record the output, so later edits can be checked for unchanged results
   - unused and missing includes (clangd `MissingIncludes: Strict` is on; `UnusedIncludes` is not)
3. **Read for convention**, yardstick = C++ Core Guidelines and mainstream idiom: types (signed/unsigned, `std::size_t` for sizes and indexes), `const` on fixed data, initialization (ES.20; a `do`/`while` that reads what its body sets is the accepted exception), names that say what a value is, debug output left in the answer path (the Makefile's `DEBUG=1` / `-DDEBUG` is the switch), blank-line grouping, `'\n'` vs `"\n"`.
4. **Write the note** to `.claude/notes/dayNN-YEAR-review-YYYY-MM-DD.md`: scope line, mechanical results, one-line overall verdict, then one `##` heading per finding naming the thing, with line numbers, what departs from convention, and why the convention exists (cite the guideline ID when there is one).
5. **Terminal:** the verdict, the findings as one-line handles, the note path. Then offer `/itemize` for a walkthrough.

## Walking findings through

- One finding per message; order by consequence (type bugs and warnings first, cosmetic last).
- Flag low confidence: "I expect you to keep this one" on taste items.
- His stated convention beats a generic rule. Plural collection / singular element (`lines`/`line`) is his deliberate style and the standard range-for idiom: do not flag it. Same for operator spacing: operands tight, spaces only around the comparator or assignment (`row_index+size < height`, PEP 8's mixed-precedence style), and `for` headers tight (`i=0`) because each clause is its own unit. He keeps part 1 and part 2 as separate functions even when one is a special case of the other: do not suggest merging them.
- After each change he makes, re-run the strict build and the test, confirm the output did not change, then move on.
- Record every outcome in the note: RESOLVED, KEPT (with reason), or DROPPED (with reason and "do not re-raise"), plus an Outcome line at the top.
