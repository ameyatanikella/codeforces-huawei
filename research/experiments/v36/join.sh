set -eu
bash build.sh join
for x in seeds short; do
 python3 runpost.py join_${x} ${x} .68 join join:WIDTH=350:DEG=17:TOLL=.13:JITTER=.047 join:WIDTH=1080:DEG=16:TOLL=.11:JITTER=.025:LEN=110 join:WIDTH=640:DEG=14:TOLL=.125:LEN=76 hist:WIDTH=570:DEG=18:MARGIN=.09:BINS=140:TOLL=.156 hist:WIDTH=988:DEG=15:TOLL=.13:JITTER=.031
done
