#!/bin/sh

directory="$( dirname "$1" )"
name="$( basename "$1" | sed 's/\.[^.]*$//')"
name="$( echo "$name" | sed 's/\([A-Z]\)/_\0/g')"
name="$( echo "$name" | cut -c2- )"
name="$( echo "$name" | tr '[[:lower:]]' '[[:upper:]]' )"

template="#ifndef _TEXTTEMPLATOR_${name}_H_
#define _TEXTTEMPLATOR_${name}_H_



#endif // !_TEXTTEMPLATOR_${name}_H_"

mkdir -p "$directory"
echo "$template" >"$1"
