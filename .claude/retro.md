# aoc retro

## 2026-10-20 — repo skeleton, util move, clangd

- [decision] Context: per-year aoc repos duplicated utils and tracked inputs. Decision: one repo `aoc/`, split by language then year (`cpp/<YEAR>/dayNN.cpp`, shared `cpp/util/`), inputs gitignored and downloaded per machine. Rationale: one shared util per language that he grows by hand; AoC asks inputs not be shared. Caveats: old years still live in `aoc_bak/` unmigrated.
- [lesson] Remote must be `git@github-personal:wksaurey/advent-of-code.git`; plain `git@github.com` authenticates as the work account.
- [lesson] clangd reads `cpp/compile_flags.txt` (`-xc++`, `-I.`, `-std=c++20`), never the Makefile. Keep the two flag sets in sync.
- [lesson] util headers renamed `str_util` / `math_util` so they cannot shadow `<string.h>` / `<math.h>`; `io` kept.

## 2026-10-21 — Makefile year arg, input path via argv, nested-repo cleanup
- [retro] `cpp/Makefile`: `make dayNN 2025` now selects the year (`YEAR_ARG` from `$(MAKECMDGOALS)` with a `.PHONY` no-op rule; `.PHONY` is required because `cpp/2025/` is a real directory). Year defaults to 2026; `YEAR=` still overrides.
- [decision] Context: input paths were hardcoded per puzzle and the run rule's `cd ..` assumed `aoc/` as cwd. Decision (Kolter's, he wrote it): inputs live in `aoc/input/<YEAR>/` (shared across languages), the run rule passes `input/$(YEAR)/day$*.txt` as `argv[1]`, and each solution reads `argv[1]` with an `argc < 2` guard. Rationale: keeps paths out of puzzle code so a year can be done in several languages. Caveats: only day01 2025 converted so far; other days still hardcode a path.
- [lesson] A relative path resolves against the process cwd that the recipe's `cd` sets, never against the binary's folder. That was the one confusion; a folder tree with "make starts here / cd lands here" resolved it.
- [lesson] `cpp/2025` was once its own repo; `git add -A` staged it as a gitlink (mode 160000), and deleting its `.git` left the gitlink in the index. Fix was `git restore --staged cpp/2025 && git add cpp/2025` from `aoc/` (it had never been committed). `git check-ignore` refuses to look inside a path the index thinks is a submodule, so verify ignores only after the gitlink is gone.
- [retro] NEXT: a `TEST=1` switch so the run rule passes `day$*_test.txt` (Kolter's pick for next session; he will write it, following the `DEBUG` pattern). Not committed at session end: Makefile change, `cpp/2025/*.cpp`.

## 2026-12-01 — 2026 day01, template path bug, clangd MissingIncludes, split util
- [lesson] "Error opening the file or file is empty!" on make day01 was not the Makefile: the 2026 template (cpp/2026/dayxx.cpp) still had int main() with a hardcoded "input/dayxx.txt", the exact caveat the 2026-10-21 entry left open ("other days still hardcode a path"). Kolter fixed day01 and the template to read argv[1].
- [lesson] clangd's include fixer loses to clang typo correction: with no <map>, std::map is diagnosed as "did you mean 'max'" (std::max is reachable through <iostream>), so gra offers only "change to max". Retype and accept from completion, or add the include by hand.
- [retro] Added cpp/.clangd with Diagnostics: MissingIncludes: Strict (at Kolter's request). Verified via headless nvim: flags std::string/stoi/vector/pair/sort that compiled only through GCC 11's transitive includes from <iostream>.
- [lesson] Teaching example named a variable copy (std::vector<std::string> copy(...)); he read it as std::copy and wrote value_pairs = std::copy(begin, end). Never name example variables after std functions.
- [lesson] Delimiters across 47 unique past inputs: space 18, single comma 11, ", " 1, " -> " 1, " | " 1, ": " 2. Whitespace split plus single-char split covers almost all; multi-char split is deferred until a puzzle needs it.
- [retro] Util state at end: str_util has splitLine (whitespace, returns vector, declared in header) beside the old splitString (output array + counter, flagged in the 2026-10-20 review, untouched). Remaining util ideas he has not built: extract-all-ints, digit grid, columns, manhattanDistance in math_util, a point/neighbors type. Review note: .claude/notes/day01-2026-review-2026-12-01.md.

## 2026-12-02 — 2026 day02 both parts, two reviews, aoc-review skill
- [lesson] "One of their examples is wrong" was his code: part 1 treated "already on this waypoint" as 0 steps on the first instruction but a full lap mid-line (pos++ after the match). Describing the inconsistency, not which reading was right, let him fix it himself.
- [lesson] std::map operator[] inserts on READ. A debug print using counts[key] recreated erased keys at 0, so `while (!map.empty())` never ended (9.4M lines in 5 s). He fixed the condition with contains() first and missed the print two lines above; tell him every [] read in the loop, prints included. Taught find + erase(iterator), ->, and why compare to end().
- [lesson] Erasing the current element inside a range-for is UB; taught clear(), `it = erase(it)`, std::erase_if.
- [decision] Context: whether to rename instruction_index to rev_waypoint_index and the wrapped value to something else. Decision: wrapped value keeps rev_waypoint_index, counter became rev_steps. Rationale: "index" implies a safe subscript; the unbounded counter is not one. Caveats: he dislikes "pos" outside the robot.
- [decision] Planning comments in day02 kept: friends new to coding read the repo and he wants the process visible. Do not re-raise plan comments as stale.
- [decision] Plural/singular range-for naming (lines/line) is his deliberate convention; not a finding.
- [lesson] Part 2 greedy (repeats cost a full lap = 6, a backwards switch = 5, so group letters and walk the ring in reverse from r) matched brute-force max on 2100 random strings; .claude/scratch/day02_greedy_check.py.
- [retro] Created .claude/skills/aoc-review/SKILL.md (review checklist, strict-flag build, note format, KEPT/DROPPED carry-forward, walkthrough rules). Loads only in sessions started inside aoc/. Division of labour (Kolter, 2026-12-02): he commits his code; Claude commits .claude/.
- [decision] Downloader CLI (Kolter, 2026-12-02): `python download_input.py 3 2026`, day and year both type=int (switched from "day03" the same day: the number is needed unpadded for the URL and for the range check, and argparse validates it for free; padding to day03 happens only when building the path). Claude added only the argparse boilerplate at his explicit request; range checks and every gate stay his.
