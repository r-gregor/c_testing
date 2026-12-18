#! /usr/bin/env bash
# fname: compile_and_run.sh
# descpt: compile *.c file and run compiled executable
# 20261207 v1
# last: 20261207
# ---

if [ ! -d ./build ]; then
	printf "[!] no 'build' durectory.\n"
	mkdir -pv ./build
fi


if [ $# -ne 1 ]; then
	printf "[e] must suply [*.c] file to compile and run\n\n"
	exit 1
else
	cfile="${1}"
fi

if [ ! -f "${cfile}" ]; then
	printf "[e] no such file: '%s'\n\n" "$cfile{}"
	exit 1
fi

cfname="${cfile%.*}"
cfname="${cfname##*/}"


# TEST
# printf "[?] command: '%s' ... " "gcc -Wall -o \"./build/${cfname}\" \"${cfile}\" && \"./build/${cfname}\""
# read -r -p "ok?"

gcc -Wall -Wno-unused-variable -o ./build/"${cfname}" "${cfile}" && ./build/"${cfname}"

