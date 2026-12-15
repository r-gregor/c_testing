#! /usr/bin/env bash
# fname: test_dir_structure_setup.sh
# descpt: create directory structure for single AOC day
# 20261202 v1
# last: 20261202
# ---

# === GLOBALS ===

unset currdir
unset global_pth
unset full_path

currdir="${PWD}"
global_pth="${currdir}"
fulpath=()

# === FUNCTIONS ===

set_dirnames() {
	for subdir in "src" "build"; do
		full_path+=( "${global_pth}/${subdir}" )
	done

	printf "[!] creating directory structure: \n"
	for newpth in "${full_path[@]}"; do
		printf "    ${newpth}\n"
	done
	read -r -p "[?] ok?"

	for newpth in "${full_path[@]}"; do
		mkdir -pv "${newpth}"
	done
}

# === MAIN ===

set_dirnames

printf "\n"
