#! /usr/bin/env bash
# fname: clean_build.sh
# descpt: remove all files (clean) in ./build directory
# 20261210 v1
# last: 20261210
# ---

if [ ! -d ./build ]; then
	printf "[!] no such directory: '%s' -- nothing to clean!"
	exit 0
fi

rm -rv ./build/*

