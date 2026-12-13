#!/bin/sh
tests="arrayview io iterator list map"

BEAFLAGS=''

for argument in $*; do
	case "$argument" in
		-B|--build-all)
			BEAFLAGS="$BEAFLAGS -B"
			;;
	esac
done

i=0
for test in $tests; do
	bin/bea build "test/$test" -q -T debug $BEAFLAGS
	error=$?
	if [ $error -eq 0 ]; then
		"test/$test/build/debug/$test"
		error=$?
	fi
	if [ $error -ne 0 ]; then
		echo "\e[31mTest $i '$test' failed (code $error)\e[39m"
	else
		echo "\e[32mTest $i '$test' succeeded\e[39m"
	fi
	i=$((i+1))
done
