#!/usr/bin/env bash
set -euo pipefail
scratch="$(mktemp -d /tmp/v23-test.XXXXXXXX)"
trap 'rm -rf -- "$scratch"' EXIT
unzip -qo ../../evidence/v23_evidence.zip -d "$scratch"
(cd "$scratch"; bash research/experiments/v23/replay-final.sh smoke) >extracted.log 2>&1
grep -E 'small DP|^points|240/240|^lifted|controlled 30|all 170|all 25' extracted.log
