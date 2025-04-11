#!/bin/sh

directory="$( dirname "$1" )"
subdir="$( echo "$directory" | cut -d'/' -f2- )"
name="$( basename "$1" | sed 's/\.[^.]*$//')"

template="#include \"texttemplator/$subdir/$name.h\"

"

mkdir -p "$directory"
echo "$template" >"$1"
