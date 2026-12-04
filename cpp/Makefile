# Run from cpp/:  make NN [2026] [test] [DEBUG=1]
# Layout: util/*.{h,cpp} shared by every year, <YEAR>/dayNN.cpp per puzzle.
# Binaries run from the input/YEAR/ folder, so input paths are just the input filename.

CXX   := g++
# the day goals: make 01 ... make 25
DAYS := $(shell seq -w 1 25)
# single-digit aliases: make 3 runs make 03
SHORT_DAYS := $(shell seq 1 9)
# a bare year on the command line picks the year: make 01 2026
# (days are filtered out first, or day 20 would be read as a year)
YEAR_ARG := $(firstword $(filter-out $(DAYS),$(filter 20%,$(MAKECMDGOALS))))
YEAR     ?= $(or $(YEAR_ARG),2026)
DEBUG ?= 0
TEST_ARG := $(firstword $(filter test,$(MAKECMDGOALS)))
TEST     ?= $(or $(TEST_ARG), 0)

ifeq ($(DEBUG), 1)
    MODE     := debug
    OPTFLAGS := -g -O0 -DDEBUG
else
    MODE     := release
    OPTFLAGS := -O2
endif

ifneq ($(TEST), 0)
    INPUT_END := _test
else
    INPUT_END :=
endif

# -I. makes #include "util/io.h" resolve to cpp/util/io.h
# -MMD -MP write a .d file per object listing the headers it used
CXXFLAGS := -Wall -Wextra -std=c++20 -I. $(OPTFLAGS) -MMD -MP

# debug and release build into separate trees, so switching never reuses stale objects
BUILD_DIR    := build/$(MODE)
UTIL_OBJ_DIR := $(BUILD_DIR)/util
DAY_OBJ_DIR  := $(BUILD_DIR)/$(YEAR)/obj
BIN_DIR      := $(BUILD_DIR)/$(YEAR)/bin

UTIL_SRC := $(wildcard util/*.cpp)
UTIL_OBJ := $(patsubst util/%.cpp,$(UTIL_OBJ_DIR)/%.o,$(UTIL_SRC))

all: help

help:
	@echo "Usage:"
	@echo "  make NN [2026] [test] [DEBUG=1]           build and run day NN, e.g. make 3 or make 03 (year defaults to 2026) (test defaults to off)"
	@echo "  make clean                                remove all build products"

$(UTIL_OBJ_DIR)/%.o: util/%.cpp | $(UTIL_OBJ_DIR)
	$(CXX) $(CXXFLAGS) -c $< -o $@

$(DAY_OBJ_DIR)/day%.o: $(YEAR)/day%.cpp | $(DAY_OBJ_DIR)
	$(CXX) $(CXXFLAGS) -c $< -o $@

$(BIN_DIR)/day%: $(DAY_OBJ_DIR)/day%.o $(UTIL_OBJ) | $(BIN_DIR)
	$(CXX) $(OPTFLAGS) $^ -o $@

# static pattern rule: only the listed day numbers match, so % never catches other goals
$(DAYS): %: $(BIN_DIR)/day%
	cd .. && ./cpp/$< input/$(YEAR)/day$*$(INPUT_END).txt

$(SHORT_DAYS): %: 0%
	@:

$(UTIL_OBJ_DIR) $(DAY_OBJ_DIR) $(BIN_DIR):
	mkdir -p $@

clean:
	rm -rf build

-include $(wildcard $(UTIL_OBJ_DIR)/*.d $(DAY_OBJ_DIR)/*.d)

# keep objects and binaries between runs instead of deleting them as intermediates
.SECONDARY:
.PHONY: all help clean $(DAYS) $(SHORT_DAYS)

# the year is not a real target; give it a silent no-op so make doesn't complain
ifneq ($(YEAR_ARG),)
.PHONY: $(YEAR_ARG)
$(YEAR_ARG):
	@:
endif

# test is not a real target; give it a silent no-op so make doesn't complain
ifneq ($(TEST_ARG),)
.PHONY: $(TEST_ARG)
$(TEST_ARG):
	@:
endif
