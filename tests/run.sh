#!/bin/sh
# Runs every tests/programs/*.gg and tests/errors/*.gg and compares the
# output (stdout and stderr together) with the matching .expected file.
cd "$(dirname "$0")/.." || exit 1
pass=0
fail=0
for program in tests/programs/*.gg tests/errors/*.gg; do
    expected="${program%.gg}.expected"
    actual=$(./interpreter < "$program" 2>&1)
    if [ "$actual" = "$(cat "$expected")" ]; then
        pass=$((pass + 1))
    else
        fail=$((fail + 1))
        echo "FAIL $program"
        echo "$actual" | diff "$expected" - | sed 's/^/    /'
    fi
done
echo "$pass passed, $fail failed"
[ "$fail" -eq 0 ]
