#!/bin/bash
# ---------------------------------------------------------------
# Parsing tests for push_swap
# Run from the folder that contains the ./push_swap binary:
#     bash test_parsing.sh
# Turn valgrind off with:
#     USE_VALGRIND=0 bash test_parsing.sh
#
# This only tests PARSING. It does not check the moves printed on
# stdout, so it still works before the sorting is written.
# ---------------------------------------------------------------

BIN=./push_swap
USE_VALGRIND=${USE_VALGRIND:-1}
PASS=0
FAIL=0
TMP_ERR=$(mktemp)
trap 'rm -f "$TMP_ERR"' EXIT

GREEN='\033[0;32m'
RED='\033[0;31m'
BLUE='\033[0;34m'
RESET='\033[0m'

if [ ! -x "$BIN" ]; then
	echo "Cannot find $BIN. Run 'make' first."
	exit 1
fi

# ---------- helpers ----------

section()
{
	echo -e "\n${BLUE}=== $1 ===${RESET}"
}

report()
{
	# $1 = description, $2 = 1 (pass) or 0 (fail), $3 = reason
	if [ "$2" = "1" ]; then
		PASS=$((PASS + 1))
		echo -e "${GREEN}[PASS]${RESET} $1"
	else
		FAIL=$((FAIL + 1))
		echo -e "${RED}[FAIL]${RESET} $1"
		[ -n "$3" ] && echo "       -> $3"
	fi
}

run()
{
	OUT=$("$BIN" "$@" 2>"$TMP_ERR")
	CODE=$?
	ERR=$(cat "$TMP_ERR")
}

check_leaks()
{
	[ "$USE_VALGRIND" = "1" ] || return 0
	command -v valgrind > /dev/null || return 0
	valgrind -q --leak-check=full \
		--errors-for-leak-kinds=definite,indirect,possible \
		--error-exitcode=42 "$BIN" "$@" > /dev/null 2>&1
	[ $? -ne 42 ]
}

# Valid input: no "Error", exit code 0, no leaks.
expect_ok()
{
	local desc=$1
	shift
	run "$@"
	if [ -n "$ERR" ]; then
		report "$desc" 0 "stderr should be empty, got: '$ERR'"
		return
	fi
	if [ "$CODE" -ne 0 ]; then
		report "$desc" 0 "exit code should be 0, got: $CODE"
		return
	fi
	if ! check_leaks "$@"; then
		report "$desc" 0 "memory leak or memory error (valgrind)"
		return
	fi
	report "$desc" 1
}

# Invalid input: "Error" on stderr, nothing on stdout, exit code not 0, no leaks.
expect_error()
{
	local desc=$1
	shift
	run "$@"
	if [ "$ERR" != "Error" ]; then
		report "$desc" 0 "stderr should be exactly 'Error', got: '$ERR'"
		return
	fi
	if [ -n "$OUT" ]; then
		report "$desc" 0 "stdout should be empty, got: '$OUT'"
		return
	fi
	if [ "$CODE" -eq 0 ]; then
		report "$desc" 0 "exit code should not be 0"
		return
	fi
	if ! check_leaks "$@"; then
		report "$desc" 0 "memory leak or memory error (valgrind)"
		return
	fi
	report "$desc" 1
}

# No output at all, exit code 0.
expect_silent()
{
	local desc=$1
	shift
	run "$@"
	if [ -n "$OUT" ] || [ -n "$ERR" ]; then
		report "$desc" 0 "should print nothing (stdout: '$OUT', stderr: '$ERR')"
		return
	fi
	if [ "$CODE" -ne 0 ]; then
		report "$desc" 0 "exit code should be 0, got: $CODE"
		return
	fi
	report "$desc" 1
}

# ---------- 1. no arguments ----------

section "No arguments"
expect_silent "no arguments: print nothing, return 0"

# ---------- 2. valid numbers ----------

section "Valid numbers"
expect_ok "single number" 42
expect_ok "two numbers" 2 1
expect_ok "three numbers" 3 2 1
expect_ok "already sorted" 1 2 3 4 5
expect_ok "reverse sorted" 5 4 3 2 1
expect_ok "zero" 0
expect_ok "negative number" -5
expect_ok "plus sign" +5
expect_ok "minus zero" -0
expect_ok "plus zero" +0
expect_ok "mixed negative and positive" -3 0 7 -10 25
expect_ok "INT_MAX" 2147483647
expect_ok "INT_MIN" -2147483648
expect_ok "INT_MIN and INT_MAX together" -2147483648 2147483647
expect_ok "leading zeros" 007 -0042
expect_ok "many leading zeros (not an overflow)" 0000000000000000000000005
expect_ok "example from the subject" 2 1 3 6 5 8
expect_ok "example from the subject (5 numbers)" 4 67 3 87 23

# ---------- 3. invalid numbers ----------

section "Invalid numbers"
expect_error "letters only" abc
expect_error "word in the middle" 0 one 2 3
expect_error "digits then letters" 12abc
expect_error "letters then digits" abc12
expect_error "empty string" ""
expect_error "empty string between numbers" 3 "" 1
expect_error "empty string with a number" "" 1
expect_error "plus sign alone" +
expect_error "minus sign alone" -
expect_error "double sign +-" +-5
expect_error "double sign -+" -+5
expect_error "double sign --" --5
expect_error "minus then letters" -foo
expect_error "decimal point" 1.5
expect_error "comma" 1,5
expect_error "hexadecimal" 0x10
expect_error "scientific notation" 1e5
expect_error "leading space" " 5"
expect_error "trailing space" "5 "
expect_error "tab character" $'5\t'
expect_error "all numbers inside one argument" "3 2 1"
expect_error "one bad value among good ones" 1 2 3 x 5

# ---------- 4. overflow ----------

section "Overflow"
expect_error "INT_MAX + 1" 2147483648
expect_error "INT_MIN - 1" -2147483649
expect_error "very big positive" 99999999999999999999
expect_error "very big negative" -99999999999999999999
expect_error "bigger than long" 9999999999999999999999999999
expect_error "valid numbers then overflow" 1 2 3 2147483648
expect_error "overflow then valid numbers" 2147483648 1 2 3

# ---------- 5. duplicates ----------

section "Duplicates"
expect_error "two equal numbers" 1 1
expect_error "duplicate at the end" 3 2 3
expect_error "duplicate far apart" 1 2 3 4 1
expect_error "duplicate neighbours" 1 2 2 3
expect_error "0 and -0" 0 -0
expect_error "5 and +5" 5 +5
expect_error "5 and 05" 5 05
expect_error "-5 and -005" -5 -005
expect_error "duplicate INT_MIN" -2147483648 -2147483648
expect_error "duplicate INT_MAX" 2147483647 2147483647

# ---------- 6. flags ----------

section "Flags"
expect_ok "--simple before numbers" --simple 3 2 1
expect_ok "--medium before numbers" --medium 3 2 1
expect_ok "--complex before numbers" --complex 3 2 1
expect_ok "--adaptive before numbers" --adaptive 3 2 1
expect_ok "--bench before numbers" --bench 3 2 1
expect_ok "flag after numbers" 3 2 1 --simple
expect_ok "flag in the middle" 3 --medium 2 1
expect_ok "strategy flag and --bench" --bench --complex 3 2 1
expect_ok "--bench after strategy flag and numbers" --simple 3 2 1 --bench
expect_ok "flags with negative numbers" --simple -3 -2 -1
expect_ok "only a flag, no numbers" --bench
expect_error "two strategy flags (last one wins)" --simple --medium 3 2 1
expect_error "unknown flag" --foo 1 2
expect_error "unknown flag after numbers" 1 2 --foo
expect_error "just two dashes" --
expect_error "flag in upper case" --SIMPLE 3 2 1
expect_error "flag with a typo" --simpel 3 2 1
expect_error "flag with a value" --simple=1 3 2 1
expect_error "single dash flag" -simple 3 2 1
expect_error "valid flag, but duplicate numbers" --simple 3 3
expect_error "valid flag, but a bad number" --bench 3 x

# ---------- 7. big inputs ----------

section "Big inputs"
BIG=$(seq -250 249 | tr '\n' ' ')
expect_ok "500 different numbers" $BIG
expect_error "500 numbers + a duplicate at the end" $BIG 0
expect_error "a duplicate at the start + 500 numbers" 0 $BIG
expect_error "500 numbers + a bad value" $BIG abc
expect_ok "500 numbers with --bench" --bench $BIG

# ---------- result ----------

echo
echo "---------------------------------"
echo -e "Passed: ${GREEN}${PASS}${RESET}   Failed: ${RED}${FAIL}${RESET}"
echo "---------------------------------"
[ "$FAIL" -eq 0 ]