#!/bin/bash
# Run each stage in sequence. A failed command stops before the next fit.
set -euo pipefail
cd "$(dirname "$0")"
for stage in "$@"; do
  date -u
  case "$stage" in
    first|second|third) script=eval_$stage.sh ;;
    audit|firstcheck|quickx) script=$stage.sh ;;
    replay)
      python3 check_fit.py > replay.log 2>&1
      cat replay.log
      continue ;;
    verify)
      for tag in mix01 mix02 mix03 repeat03 tune04;do
        python3 ../../tools/cf_local.py verify "$tag" --workers "${WORKERS:-4}" > "verify-$tag.log" 2>&1
        head -1 "verify-$tag.log"
      done
      continue ;;
    *) echo "Unknown stage $stage" >&2; exit 1 ;;
  esac
  echo "$stage"
  bash "$script" > "$stage.log" 2>&1 || {
    tail -15 "$stage.log" >&2
    exit 1
  }
  tail -5 "$stage.log"
done
date -u
