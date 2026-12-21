set -eu
bash build.sh hist
for x in seeds short; do
 python3 runpost.py hist_${x} ${x} .57 hist hist:WIDTH=988:DEG=15:TOLL=.13:JITTER=.031 hist:WIDTH=1480:DEG=16:TOLL=.1:JITTER=.02 hist:WIDTH=528:DEG=12:TOLL=.1:JITTER=.03:LEN=82 hist:WIDTH=450:DEG=18:MARGIN=.09:BINS=140 rapid dual:WIDTH=850:TOLL=.12:DEG=14:JITTER=.038
done
