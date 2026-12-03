#! /usr/bin/env bash
# fname: commands
# descpt: build and run tests
# 20261203 v1
# last: 20261203
# ---

# bild
# gcc -Wall -o load-ints-into-array-test load-ints-into-array-test.c
make -f ./testing_makefile 2>/dev/null 1>&2

# # test 1
# NUM=128
# grep $NUM input_day_01.txt && echo "---" && ./test | grep ": $NUM"
# NUM=795
# grep $NUM input_day_01.txt && echo "---" && ./test | grep ": $NUM"
# NUM=459
# grep $NUM input_day_01.txt && echo "---" && ./test | grep ": $NUM"
# cat input_day_01.txt
# NUM=603
# grep $NUM input_day_01.txt && echo "---" && ./test | grep ": $NUM"

# test 2
# cat input_day_01.txt | tail -n 10 && echo "---" && ./test | tail -n 10
printf "last 10 numbers from file:\n"
cat input_day_01.txt | tail -n 10 | tr '\n' ' ' \
	&& printf "\n" \
	&& ./load-ints-into-array-test | tail -n 10 | tr '\n' ' ' \
	&& printf "\nlast 10 numbers from aray\n\n"

