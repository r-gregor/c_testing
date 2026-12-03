#! /usr/bin/env bash
# fname: commands
# descpt: build and run tests
# 20261203 v1
# last: 20261203
# ---

# # test 1
# NUM=128
# grep $NUM input_day_01.txt && echo "---" && ./load-ints-into-array-test | grep ": $NUM"
# NUM=795
# grep $NUM input_day_01.txt && echo "---" && ./load-ints-into-array-test | grep ": $NUM"
# NUM=459
# grep $NUM input_day_01.txt && echo "---" && ./load-ints-into-array-test | grep ": $NUM"
# cat input_day_01.txt
# NUM=603
# grep $NUM input_day_01.txt && echo "---" && ./load-ints-into-array-test | grep ": $NUM"

# load-ints-into-array-test 2
printf "last 10 numbers from file:\n"
cat input_day_01.txt | tail -n 10 | tr '\n' ' ' \
	&& printf "\n" \
	&& ./load-ints-into-array-test | tail -n 10 | tr '\n' ' ' \
	&& printf "\nlast 10 numbers from aray\n\n"

