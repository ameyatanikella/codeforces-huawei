#!/bin/bash
set -euo pipefail
cd "$(dirname "$0")/../cf_local"
export WORKERS=${WORKERS:-4}
bash pipeline.sh quickx >pipelineX.log 2>&1
bash packd.sh >packd.log 2>&1
