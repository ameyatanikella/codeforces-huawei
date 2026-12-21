#!/usr/bin/env bash
set -euo pipefail
scratch="$(mktemp -d /tmp/v24-test.XXXXXXXX)"
trap 'rm -rf -- "$scratch"' EXIT
unzip -qo ../../evidence/v24_evidence.zip -d "$scratch"
(cd "$scratch"; shasum -a 256 -c SHA256SUMS && bash research/experiments/v24/replay.sh smoke) >extracted.log 2>&1
grep -E 'small DP|^points|240/240|^paired |controlled 30|all 170|all 25|independently rescored|v24 vs v23' extracted.log
