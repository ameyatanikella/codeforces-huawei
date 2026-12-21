set -eu
bash assemble.sh cleartest trialpack
python3 exact36.py tiny0 v20 v27b cleartest trialpack trialpack.mock
