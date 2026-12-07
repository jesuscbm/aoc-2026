#!/usr/bin/env bash
# Time every built solution against its day's input.
#
# Each binary runs RUNS times and the fastest run is reported, since the
# minimum is the most stable number on a machine with frequency scaling.
# Times are wall clock and include process startup (a few ms per binary).
#
# Variants of a part are files whose name starts with the part's name
# (two_fast, two_slower, ... are variants of two). The total counts only the
# fastest version of each part; the others are marked with "-".
#
# Usage: ./bench.sh [RUNS]   (default 20)

set -euo pipefail
cd "$(dirname "$0")"

runs=${1:-20}
total_us=0

echo "* = fastest version of its part, counted in the total"
printf '%-18s %10s\n' "binary" "min (ms)"
printf '%-18s %10s\n' "------" "--------"

for dir in d*/; do
	dir=${dir%/}
	input=$dir/input
	[[ -f $input ]] || { echo "$dir: no input, skipped"; continue; }

	declare -A part_best=() part_bin=()
	lines=()

	for src in "$dir"/*.cpp; do
		bin=${src%.cpp}
		name=$(basename "$bin")
		[[ -x $bin ]] || { echo "$bin: not built, skipped"; continue; }

		best=
		for ((i = 0; i < runs; i++)); do
			start=$EPOCHREALTIME
			"$bin" "$input" >/dev/null
			end=$EPOCHREALTIME
			us=$(( ${end/[.,]/} - ${start/[.,]/} ))
			if [[ -z $best || $us -lt $best ]]; then best=$us; fi
		done

		part=${name%%_*}
		if [[ -z ${part_best[$part]:-} || $best -lt ${part_best[$part]} ]]; then
			part_best[$part]=$best
			part_bin[$part]=$bin
		fi
		lines+=("$bin $best")
	done

	for line in "${lines[@]}"; do
		read -r bin best <<<"$line"
		part=$(basename "$bin"); part=${part%%_*}
		mark="-"
		[[ ${part_bin[$part]} == "$bin" ]] && mark="*"
		printf '%s %-16s %10d.%03d\n' "$mark" "$bin" $((best / 1000)) $((best % 1000))
	done
	for part in "${!part_best[@]}"; do
		total_us=$((total_us + part_best[$part]))
	done
	unset part_best part_bin
done

printf '%-18s %10s\n' "------" "--------"
printf '%-18s %10d.%03d\n' "total" $((total_us / 1000)) $((total_us % 1000))
