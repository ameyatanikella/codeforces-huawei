set -eu
D=research/experiments/meridian
export WORKERS=${WORKERS:-5} CLOCKED=1
python3 $D/panel.py delta25 traits80315:0,spread90531:0,dag65037:0 2.0 9493713 dunlin dunlin:r r4raw mr36 mr37 mr14 fieldN:0 mr59 mr60 harbor:0 harbor:49152 harbor:57344 cascade:0 cascade:256 cascade:2048 cascadeN:257 compass:1 compass:2 compass:8 compassN:0 channel:1 channel:2 channel:16 channel:32 channel:64 channelN:0 channelN:16 moor:0 moor:8 moor:32 moor:66 moorN:0
