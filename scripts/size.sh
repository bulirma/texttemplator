#!/bin/sh

headers="$( find include/texttemplator -name "*.h" )"
sources="$( find src -name "*.cpp" )"
tests="$( find tests -name "*.cpp" )"
by_one="$( printf "%s\n%s\n%s\n" "$headers" "$sources" "$tests" | \
    while read -r fn; do echo "$( grep -v '^\s*$' $fn | wc -l ) $fn"; done )"
echo "$by_one"
printf "total: %s\n" "$( echo "$by_one" | cut -d' ' -f1 | paste -sd+ | bc )"
