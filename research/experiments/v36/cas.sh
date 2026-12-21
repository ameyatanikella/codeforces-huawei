set -eu
bash build.sh cascade
for g in short seeds; do
python3 runpost.py casc_$g $g .6 cascade cascade:WIDTH=96:CAP=6:JITTER=.03 cascade:WIDTH=10:CAP=3:DEG=7:LEN=54 cascade:TOLL=.36:JITTER=.08:LEN=168 cascade:TOLL=.21:DISC=0:WIDTH=48:LEN=64:DEG=15
done
