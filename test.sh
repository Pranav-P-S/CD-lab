#!/usr/bin/env bash
# Builds the programs and compares what they print with the saved sample output.
# Usage: bash test.sh [folder...]
#
# program.in        what is typed            program.out        what is printed
# program.case.in   another run              program.case.out
# expected/         files that the program should write
set -uo pipefail
cd "$(dirname "$0")"
bash build.sh "$@" || exit 1

passed=0
failed=0

# Compares two files, ignoring Windows line endings.
compare() {
    if diff -u --label "expected: $1" --label "actual" <(tr -d '\r' < "$1") <(tr -d '\r' < "$2"); then
        passed=$((passed + 1))
    else
        failed=$((failed + 1))
    fi
}

test_folder() {
    local folder=${1%/}
    local out=build/$folder expected case input file
    for expected in "$folder"/*.out; do
        [ -e "$expected" ] || continue
        case=$(basename "$expected" .out)
        input=$folder/$case.in
        [ -e "$input" ] || input=/dev/null
        (cd "$out" && timeout 10 "./${case%%.*}") < "$input" > "$out/$case.actual" 2>&1
        compare "$expected" "$out/$case.actual"
    done
    for file in "$folder"/expected/*; do
        [ -e "$file" ] && compare "$file" "$out/$(basename "$file")"
    done
}

if [ $# -eq 0 ]; then
    set -- cycle-*/*/
fi
for folder in "$@"; do
    test_folder "$folder"
done
echo "$passed passed, $failed failed"
[ "$failed" -eq 0 ]
