#!/bin/bash
# Keep the saved-history algorithm trials and live timing measurements strictly serial.
set -euo pipefail
cd "$(dirname "$0")/../v36"
export D="$(cd ../../.. && pwd)/bin/v36_study"
export S=../../sources/former_names/solver_v27b.cpp
export WORKERS=4
bash next36.sh firstblue projected onset wing2 annulus >pipeline19.log 2>&1
tail -12 pipeline19.log
