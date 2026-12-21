set -eu
D=research/experiments/meridian
python3 $D/arena.py shared:26077:2 flat:19413:2 tight:671293:2 high:31579:2 loose:31973:2
CPU=1 python3 $D/release5.py mr59 mr60
