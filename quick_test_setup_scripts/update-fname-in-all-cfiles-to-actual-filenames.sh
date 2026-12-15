#! /usr/bin/env bash
# fname: update-fname-in-all-cfiles-to-actual-filenames.sh
# descpt: update fname in all c-files in currdir to actual filename
# 20261209 v1
# last: 20261209
# ---


grep ' * fname' ./**c
read -r -p "[?] ok?"

for FFF in *c; do echo $FFF; sed -n "s/ \* fname: .*/ * fname: $FFF/p" $FFF; done | less
read -r -p "[?] ok?"

for FFF in *c; do echo $FFF; grep ' * fname' $FFF; sed -n "s/ \* fname: .*/ * fname: $FFF/p" $FFF; done | less
read -r -p "[?] ok?"

for FFF in *c; do sed -i "s/ \* fname: .*/ * fname: $FFF/" $FFF; done
for FFF in *c; do echo $FFF; grep ' * fname' $FFF; sed -n "s/ \* fname: .*/ * fname: $FFF/p" $FFF; done | less

