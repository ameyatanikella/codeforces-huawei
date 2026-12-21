set -eu
python3 bench.py split.csv .925 v20,v25,v26 12345 "$BINDIR"/direct/*.in "$BINDIR"/mirror/*.in
python3 split.py|tee split.log
