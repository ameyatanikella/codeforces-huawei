set -eu
bash build.sh ladder
export WORKERS=6
python3 historypost.py lad1 snapshots .28 islands ladder ladder:UP=15:DOWN=2 ladder:UP=4:DOWN=4:BREADTH=1.48:LEN=50 ladder:UP=6:DOWN=5 ladder:UP=12:DOWN=3:BREADTH=.3 ladder:UP=3:DOWN=3:BATH=.083 ladder:UP=7:DOWN=3:BATH=.156:STEPS=14:LEN=64
