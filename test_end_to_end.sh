#!/bin/sh

set -u

project_dir=$(CDPATH= cd -- "$(dirname -- "$0")" && pwd)
temporary_dir=$(mktemp -d "${TMPDIR:-/tmp}/matrix-e2e.XXXXXX") || exit 1
trap 'rm -rf "$temporary_dir"' EXIT HUP INT TERM

binary="$temporary_dir/matrix"
if ! g++ -std=c++11 -Wall -Wextra -pedantic "$project_dir/matrix.cpp" -o "$binary"; then
    echo "FAIL: could not compile matrix.cpp" >&2
    exit 1
fi

failures=0
tests=0

run_case()
{
    name=$1
    expected_status=$2
    expected_stdout=$3
    expected_stderr=$4
    input=$5

    tests=$((tests + 1))
    if printf '%b' "$input" | "$binary" >"$temporary_dir/actual.out" 2>"$temporary_dir/actual.err"; then
        actual_status=0
    else
        actual_status=$?
    fi

    if [ -n "$expected_stdout" ]; then
        printf '%s\n' "$expected_stdout" >"$temporary_dir/expected.out"
    else
        : >"$temporary_dir/expected.out"
    fi

    if [ -n "$expected_stderr" ]; then
        printf '%s\n' "$expected_stderr" >"$temporary_dir/expected.err"
    else
        : >"$temporary_dir/expected.err"
    fi

    if [ "$actual_status" -eq "$expected_status" ] &&
        cmp -s "$temporary_dir/expected.out" "$temporary_dir/actual.out" &&
        cmp -s "$temporary_dir/expected.err" "$temporary_dir/actual.err"; then
        printf 'PASS: %s\n' "$name"
    else
        failures=$((failures + 1))
        printf 'FAIL: %s (exit status %s, expected %s)\n' \
            "$name" "$actual_status" "$expected_status"
        diff -u "$temporary_dir/expected.out" "$temporary_dir/actual.out" || true
        diff -u "$temporary_dir/expected.err" "$temporary_dir/actual.err" || true
    fi
}

run_case "addition with real matrices" 0 "[6 8;10 12]" "" \
    "[1 2;3 4]\n+\n[5 6;7 8]\n"
run_case "addition with complex values and cancellation" 0 "[3 7;2i 3]" "" \
    "[1+i 2;-i 4]\n+\n[2-i 5;3i -1]\n"
run_case "addition rejects mismatched dimensions" 1 "" "ERROR" \
    "[1 2;3 4]\n+\n[1 2 3;4 5 6]\n"
run_case "addition rejects invalid second matrix" 1 "" "ERROR" \
    "[1 2]\n+\n[1 x]\n"
run_case "addition rejects missing second matrix" 1 "" "ERROR" \
    "[1 2]\n+\n"

run_case "subtraction with real matrices" 0 "[3 2;-4 -4]" "" \
    "[5 4;3 2]\n-\n[2 2;7 6]\n"
run_case "subtraction with complex values" 0 "[3 2;1+2i -2]" "" \
    "[5 3;2+i 4]\n-\n[2 1;1-i 6]\n"
run_case "subtraction rejects mismatched dimensions" 1 "" "ERROR" \
    "[1 2]\n-\n[1;2]\n"

run_case "multiplication with real matrices" 0 "[19 22;43 50]" "" \
    "[1 2;3 4]\n*\n[5 6;7 8]\n"
run_case "multiplication with complex values" 0 "[5+5i]" "" \
    "[1+2i]\n*\n[3-i]\n"
run_case "multiplication rejects incompatible dimensions" 1 "" "ERROR" \
    "[1 2]\n*\n[3 4]\n"

run_case "power one returns the original matrix" 0 "[1 2;3 4]" "" \
    "[1 2;3 4]\n^\n1\n"
run_case "power two" 0 "[7 10;15 22]" "" \
    "[1 2;3 4]\n^\n2\n"
run_case "power accepts leading zeros" 0 "[7 10;15 22]" "" \
    "[1 2;3 4]\n^\n02\n"
run_case "power rejects zero" 1 "" "ERROR" "[1]\n^\n0\n"
run_case "power rejects non-square matrices" 1 "" "ERROR" \
    "[1 2 3;4 5 6]\n^\n2\n"
run_case "power rejects negative values" 1 "" "ERROR" \
    "[1 2;3 4]\n^\n-2\n"
run_case "power rejects non-integer text" 1 "" "ERROR" \
    "[1]\n^\n2.5\n"
run_case "power rejects integer overflow" 1 "" "ERROR" \
    "[1]\n^\n99999999999999\n"

run_case "transpose rectangular matrix" 0 "[1 4;2 5;3 6]" "" \
    "[1 2 3;4 5 6]\nT\n"
run_case "transpose a single cell" 0 "[i]" "" "[i]\nT\n"

run_case "determinant real matrix requiring row swap" 0 "15.2" "" \
    "[1 -2.5;4 5.2]\nD\n"
run_case "determinant complex matrix" 0 "4+2i" "" \
    "[1+i 2;0 3-i]\nD\n"
run_case "determinant singular matrix" 0 "0" "" \
    "[1 2;2 4]\nD\n"
run_case "determinant rejects non-square matrix" 1 "" "ERROR" \
    "[1 2 3;4 5 6]\nD\n"

run_case "inverse real matrix" 0 "[-2 1;1.5 -0.5]" "" \
    "[1 2;3 4]\nI\n"
run_case "inverse complex one-cell matrix" 0 "[0.5+0.5i]" "" \
    "[1-i]\nI\n"
run_case "inverse rejects singular matrix" 1 "" "ERROR" \
    "[1 2;2 4]\nI\n"
run_case "inverse rejects non-square matrix" 1 "" "ERROR" \
    "[1 2 3;4 5 6]\nI\n"

run_case "division by real matrix" 0 "[2 2]" "" \
    "[4 6]\n/\n[2 0;0 3]\n"
run_case "division by complex matrix" 0 "[i]" "" \
    "[1+i]\n/\n[1-i]\n"
run_case "division rejects singular divisor" 1 "" "ERROR" \
    "[1 2]\n/\n[1 2;2 4]\n"
run_case "division rejects incompatible dimensions" 1 "" "ERROR" \
    "[1 2 3]\n/\n[1 0;0 1]\n"

run_case "invalid matrix input prints ERROR" 1 "" "ERROR" "[1 x]\nT\n"
run_case "unknown operation prints ERROR" 1 "" "ERROR" "[1]\nX\n"
run_case "multi-character operation prints ERROR" 1 "" "ERROR" \
    "[1]\nTranspose\n"
run_case "missing operation prints ERROR" 1 "" "ERROR" "[1]\n"

make_row_matrix()
{
    count=$1
    matrix_text="["
    expected_transpose="["
    index=0
    while [ "$index" -lt "$count" ]; do
        [ "$index" -eq 0 ] || {
            matrix_text="$matrix_text "
            expected_transpose="$expected_transpose;"
        }
        matrix_text="${matrix_text}1"
        expected_transpose="${expected_transpose}1"
        index=$((index + 1))
    done
    printf '%s]|%s]\n' "$matrix_text" "$expected_transpose"
}

make_column_matrix()
{
    count=$1
    matrix_text="["
    expected_transpose="["
    index=0
    while [ "$index" -lt "$count" ]; do
        [ "$index" -eq 0 ] || {
            matrix_text="$matrix_text;"
            expected_transpose="$expected_transpose "
        }
        matrix_text="${matrix_text}1"
        expected_transpose="${expected_transpose}1"
        index=$((index + 1))
    done
    printf '%s]|%s]\n' "$matrix_text" "$expected_transpose"
}

row_case=$(make_row_matrix 100)
row_matrix=${row_case%%|*}
row_transpose=${row_case#*|}
run_case "accepts 100 columns through CLI" 0 "$row_transpose" "" \
    "${row_matrix}\nT\n"

column_case=$(make_column_matrix 100)
column_matrix=${column_case%%|*}
column_transpose=${column_case#*|}
run_case "accepts 100 rows through CLI" 0 "$column_transpose" "" \
    "${column_matrix}\nT\n"

run_case "rejects 101 columns through CLI" 1 "" "ERROR" \
    "$(make_row_matrix 101 | cut -d '|' -f 1)\nT\n"
run_case "rejects 101 rows through CLI" 1 "" "ERROR" \
    "$(make_column_matrix 101 | cut -d '|' -f 1)\nT\n"

printf '\nEnd-to-end tests: %s run, %s failed.\n' "$tests" "$failures"
exit "$([ "$failures" -eq 0 ] && echo 0 || echo 1)"
