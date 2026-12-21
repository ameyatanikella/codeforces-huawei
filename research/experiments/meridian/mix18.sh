set -eu
D=research/experiments/meridian
export WORKERS=${WORKERS:-5} CLOCKED=1
python3 $D/panel.py mix18 high611413:0:0:15,loose41137:0:8:18,flat64031:0:10:20,tight59133:0:10:20,shared32567:0:11:16 2.0 703591383 dunlin mr14 mr30 learn:0 learn:128 learn:8 learnN:128 learnN:1 closure:1 closureN:1 softcut:256 softcut:257 softcut:264 softcut:768 softcut:1288 softcutN:256 softlearn:256 softlearnN:256 weave:0 weave:1 weave:32 weave:256 weave:512 weaveN:0 field:0 field:1 field:8 field:16 field:32 field:256 field:1024 fieldN:0 fieldN:4
