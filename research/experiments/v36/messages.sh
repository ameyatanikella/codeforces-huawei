set -eu
export WORKERS=5
bash build.sh messages
python3 historypost.py msg1 snapshots .31 islands messages messages:BILL=0:CHI=.2:TEMP=.10:STRENGTH=.8 messages:TEMP=.09:ROUNDS=2:STRENGTH=.44 messages:ROUNDS=7:STRENGTH=1:WIDTH=845 messages:RADIUS=1:TEMP=.21:STRENGTH=.9:AVOID=.08 messages:TEMP=.345:DAMP=.43:STRENGTH=.6:ROUNDS=3 messages:BILL=.7:CHI=.08:TEMP=.14:STRENGTH=.55:ROUNDS=5
