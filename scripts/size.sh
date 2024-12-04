#!/bin/sh

headers="$( find include/texttemplator -name "*.h" )"
sources="$( find src -name "*.cpp" )"

by_one="$( printf "%s\n%s" "$headers" "$sources" | while read -r fn; do wc -l $fn; done )"
echo "$by_one"
printf "total: %s\n" "$( echo "$by_one" | cut -d' ' -f1 | paste -sd+ | bc )"
