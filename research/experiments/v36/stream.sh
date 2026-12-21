set -eu
bash build.sh stream
for x in seeds short; do
 python3 runpost.py stream_${x} ${x} .62 stream stream:WIDTH=384:DEG=12:SPAN=18 stream:WIDTH=2200:DEG=15:SPAN=12 stream:EXTRA=2:WIDTH=720:DEG=11:CAP=4 stream:WIDTH=1300:DEG=23:ETA=.018:FEE=.18 rapid dual:WIDTH=850:TOLL=.12:DEG=14:JITTER=.038
done
