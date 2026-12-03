# Input downloader — review of two scripts, and a design for yours

Design only. No code here on purpose: the downloader is yours to write (see `aoc/CLAUDE.md`).

## Verdict

Neither script is a good base. Paulson's gets the courtesy right (a User-Agent naming its owner) and nothing else; mutammim's does more but would likely be blocked by AoC and can write an error page into your input file without noticing. Take the User-Agent idea from Paulson, the "fetch the puzzle page too" idea from mutammim if you want it, and build the safety parts yourself: cache check, unlock check, throttle, response validation.

## The two scripts

### Paulson, `get_input.py`

Good:
- **The named User-Agent** carries his contact details, which is exactly what AoC's automation guidelines ask for.
- **Prints to stdout with a preview on stderr**, so you choose where the file goes and still see that it looks right.
- **One job, one request.** Its own header says "DO NOT run this in a loop, just once."

Weak:
- **The session cookie is hardcoded in the source.** One commit and your login is public.
- **It shells out to `curl` with `shell=True`** and imports `requests` without using it. Two ways to do the same thing, and the riskier one is the one in use.
- **No cache check.** Run it twice and it downloads twice.
- **No check that the download worked.** Before unlock, or with an expired cookie, AoC returns an error message as text, and that text becomes your "input".

### mutammim, `main.py` (last pushed 2021-12, 0 stars)

Good:
- **Also saves the puzzle text** as Markdown, one file per part. Handy offline, and it is where your `_test.txt` examples come from.
- **Notices an unreleased day**, by finding no `<article>` on the page. That is the only check of any kind in either script.

Weak:
- **The session ID is a command-line argument.** It lands in your shell history and is visible in `ps` to anything else on the machine. This is the worst way to pass a secret.
- **No User-Agent, so requests go out as `python-requests`.** The automation guidelines say the AoC author will most likely block generic agents like that.
- **No status check.** The input is written whatever comes back. The unreleased-day check runs after `input.txt` is already written, and it is about the puzzle page, not the input.
- **Strips the trailing newline from the input.** That changes the bytes AoC gave you. Your parser should decide what to do with whitespace, not the downloader.
- **Always writes `./input.txt` in the current folder**, so every day overwrites the last one.
- **Two requests per run, no spacing, no cache.**
- **Files are opened and never closed.**

## What AoC asks of a tool like this

From the r/adventofcode automation wiki ([mirror](https://reddit.birdcat.cafe/r/adventofcode/wiki/faqs/automation); Reddit itself blocks the fetcher) and [adventofcode.com/2025/about](https://adventofcode.com/2025/about):

- **Cache inputs.** An input never changes, so once you have it you never need to fetch it again. A manual re-fetch of a corrupted file is fine within your throttle.
- **Throttle.** The one hard number on the wiki is 15 minutes (900 seconds), and it is for the private-leaderboard JSON. Inputs have no published number; "space your requests out, never in a tight loop" is the ask.
- **User-Agent with the maintainer's contact**: your repo URL and your email. "The person who maintains the code", which here is you.
- **Do not request before unlock.** Puzzles unlock at **midnight EST (UTC-5)**, Dec 1 onward. Since 2025 there are **12 days, not 25** ("ending mid-December"). Years 2015 to 2024 have 25.
- **Do not publish inputs or puzzle text.** Your `.gitignore` already covers `input/` and `.env`. If you also save puzzle text, it needs ignoring too.

## A design for yours

Think of a run as a short chain of gates, cheapest first. Each gate can stop the run, and **the network is the last gate, not the first**.

1. **Load config.** Read the session cookie and your User-Agent contact from `.env`. If the cookie is missing, stop with a message saying where to get it. Never print the cookie, even in an error.
2. **Work out the target path.** Use the same layout the Makefile reads, `input/YEAR/dayNN.txt` with the zero-padded day, so `make day03` finds what the downloader saved without either side knowing about the other.
3. **Cache gate.** If that file already exists and is not empty, report "already have it" and stop. No request at all.
4. **Range and unlock gate.** Is the day valid for that year (1-25 up to 2024, 1-12 from 2025)? Has it unlocked yet in UTC-5? If not, say how long until it does and stop. Use the clock rather than an "is it there yet" request; the first is free and the second is exactly what AoC asks you not to do.
5. **Throttle gate.** Each run is a new process, so the time of the last request has to be kept somewhere that outlives the run: a tiny state file next to the cache works. If the last request was too recent, either wait or refuse. Pick the gap yourself (a few seconds is polite for a once-a-day tool) and keep it as a named constant.
6. **Request.** One GET, with the cookie and your User-Agent.
7. **Validate before writing.** Only a success status gets saved. Expect three failure shapes: not unlocked yet (should not happen after gate 4), not logged in or an expired cookie (tell yourself to refresh `.env`), and anything else (show the status). Record the request time in the throttle file whether it succeeded or not, since AoC counted it either way.
8. **Write safely.** Write to a temporary file and rename it into place. A half-written file would otherwise pass the cache gate on the next run and never be fixed. Keep the bytes exactly as received.

That order is the whole rate-limiting story. Most runs never reach gate 6, because the cache answers first.

### Decisions that are yours

- **Library or standard library** for the HTTP request and for reading `.env`. `requests` plus `python-dotenv` is the common pair; `urllib` plus reading the file yourself avoids installing anything. Both are normal.
- **Single day only, or also "every missing day of a year"?** A batch mode is where the throttle stops being theory: it should pass every day through the same gates and wait between real requests.
- **Puzzle text too?** It is where the example input for `_test.txt` lives, but pulling examples out of the HTML reliably is fiddly. Copying the example by hand is the usual answer. If you do save the text, it goes under a gitignored folder.
- **How you run it.** `python get_input.py 3 2025` mirrors your Makefile's shape; a `make input day03 2025` target is a later convenience, not a starting point.
- **Language.** Python is the usual choice even for a C++ AoC repo, since the downloader runs once a day and HTTP is a pain in C++. It also seeds your `python/` folder.

### Ways to check your own work

- **Run it twice in a row.** The second run must make zero requests. That one test proves the cache gate.
- **Point it at a future day.** It must refuse without touching the network.
- **Put a bad cookie in `.env`.** It must leave no file behind and say the cookie is the problem.
- **Run a batch.** The timestamps between real requests must respect your gap.

## Progress and decisions, 2026-12-02

Decided: CLI `download_input.py DAY [YEAR]` (ints, year defaults 2026, validated); throttle is a 5 s sleep immediately before the request (author asked "maybe one every few seconds", aocd #59); stdlib `urllib.request`; cookie var `AOC_SESSION`, `USER_AGENT` with repo URL + email kept in .env; on HTTP failure print status + AoC's body and save nothing. Remaining gates and fixes are listed in the 2026-12-02 retro entry.
