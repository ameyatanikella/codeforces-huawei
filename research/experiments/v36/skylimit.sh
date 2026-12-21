set -eu
bash build.sh reroute movebeam
export WORKERS=6
python3 skylimit.py sky1 6.25 reroute:BEGIN=.47 reroute:BEGIN=.67 reroute:BEGIN=.82:RELU=-1.39 post36base:WIDTH=985:FEE=.136:DEG=19 unsorted:WIDTH=890 movebeam:WIDTH=980:HEAT=.044:STICK=1:RADIUS=3.6:PUSH=.37:TOLL=.12:DEG=16
