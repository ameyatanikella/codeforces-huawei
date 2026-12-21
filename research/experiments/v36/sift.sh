set -eu
bash build.sh sift
for x in seeds short; do
 python3 runpost.py sift_${x} ${x} .6 sift sift:WIDTH=420:DEG=9:EXTRA=2:MARGIN=.12 sift:WIDTH=1900:MERGE=2 sift:WIDTH=1250:DEG=24:ETA=.024:FEE=.15:SPAN=9 sift:WIDTH=800:DEG=17:MERGE=0:ALWAYS=0:MARGIN=4 rapid:LEN=61:DEG=12:WIDTH=740 rapid
done
