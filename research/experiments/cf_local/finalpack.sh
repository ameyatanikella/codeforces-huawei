#!/bin/bash
set -euo pipefail
cd "$(dirname "$0")"
source ../v36/low_power_check.sh
stem=$1;shift
mkdir -p ../../../bin/cf_local/packcheck
temp=$(mktemp -d "$PWD/../../../bin/cf_local/packcheck/$stem.XXXXXXXX")
echo "$temp"
archive=../../evidence/"${stem}_evidence.zip"
python3 bundle.py "$temp/proof.zip" "$@"
python3 -m zipfile -e "$temp/proof.zip" "$temp/tree"
(
cd "$temp/tree"
python3 research/experiments/cf_local/reproduce.py inventory.json --all -j "${WORKERS:-4}"
)
ln "$temp/proof.zip" "$archive"
shasum -a 256 "$archive"
