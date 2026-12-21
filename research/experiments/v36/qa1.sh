set -e
python3 assembly.py cleartest trialpack
bash audit36.sh cleartest asan
python3 exact36.py tiny0 v20 v27b cleartest trialpack trialpack.mock
