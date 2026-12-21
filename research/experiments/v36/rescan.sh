set -eu
bash build.sh rescue
python3 rescan.py resc1 .047 rescue:WIDTH=138:DEG=14:SPAN=4 rescue:WIDTH=420:DEG=18:SPAN=6 rescue:WIDTH=810:DEG=16:ETA=.029:SPAN=1
python3 statres.py resc1
