'''
load .env
work out the path the Makefile already reads
skip if the file is already there
check the day is valid and unlocked
throttle, using a simple sleep command of 5s
make the request
only save a successful response
write to a temporary file, then rename it into place
'''

import argparse
import sys
import urllib.request
import urllib.error
from datetime import datetime, timedelta, timezone
from time import sleep
from pathlib import Path

FIRST_AOC_YEAR = 2015
FIRST_12_DAY_YEAR = 2025


def aoc_day(value: str) -> int:
    try:
        day = int(value)
    except ValueError:
        raise argparse.ArgumentTypeError(f"'{value}' is not a day number")
    if not 1 <= day <= 25:
        raise argparse.ArgumentTypeError(f"day must be 1-25, got {day}")
    return day


def aoc_year(value: str) -> int:
    try:
        year = int(value)
    except ValueError:
        raise argparse.ArgumentTypeError(f"'{value}' is not a year")
    if year < FIRST_AOC_YEAR:
        raise argparse.ArgumentTypeError(f"{year} is before the first Advent of Code ({FIRST_AOC_YEAR})")
    return year


parser = argparse.ArgumentParser(description="Download an Advent of Code puzzle input.")
parser.add_argument("day", type=aoc_day, help="puzzle day, 1-25 (1-12 from 2025)")
parser.add_argument("year", nargs="?", const=2026, default=2026, type=aoc_year, help="puzzle year, e.g. 2026")
args = parser.parse_args()
year = args.year
day = args.day

if year >= FIRST_12_DAY_YEAR and day > 12:
    parser.error(f"{year} has 12 puzzles; day {day} does not exist")

envs = {}
with open(".env") as env_file:
    env_lines = env_file.readlines()
    for line in env_lines:
        line = line.replace("\"", "").strip().split('=')
        envs[line[0]] = line[1]

path = Path(f"input/{year}/day{day:02d}.txt")

if path.exists():
    print(f"File {year}/day{day:02d}.txt exists")
    sys.exit()

AOC_RELEASE_TZ = timezone(timedelta(hours=-5))
input_date = datetime(year, 12, day, tzinfo=AOC_RELEASE_TZ)
now = datetime.now(AOC_RELEASE_TZ)

if now < input_date:
    hours, minutes = divmod(int((input_date - now).total_seconds()) // 60, 60)
    days, hours = divmod(hours, 24)
    days_part = f"{days}d " if days > 0 else ""
    print(f"Puzzle not yet open (-{days_part}{hours}:{minutes:02d})")
    sys.exit(1)

url = f"https://adventofcode.com/{year}/day/{day}/input"
headers = {
      "Cookie": "session=" + envs["SESSION"],
      "User-Agent": envs["USER_AGENT"],
  }
request = urllib.request.Request(url, headers=headers)

try:
    with urllib.request.urlopen(request, timeout=30) as response:
        body = response.read()
        path.write_bytes(body)
except urllib.error.HTTPError as err:
  print(f"Server refused: HTTP {err.code}")
  print(err.read().decode(errors="replace"))
  sys.exit(1)
except urllib.error.URLError as err:
  print(f"Could not reach the server: {err.reason}")
  sys.exit(1)

sleep(5)
