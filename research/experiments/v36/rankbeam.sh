set -e
bash build.sh rankbeam
for g in seeds short; do
 python3 runpost.py teacher_$g $g .7 rankbeam rankbeam:MODEL=0:WIDTH=256:DEG=10 rankbeam:MODEL=3:WIDTH=400:SIEVE=3 rankbeam:MODEL=1:WIDTH=480:MIX=.55 rankbeam:MODEL=2:WIDTH=832:MIX=1:SIEVE=6:JITTER=.032 rankbeam:MODEL=2:WIDTH=1200:MIX=.52:TOLL=.12:JITTER=.04 dual:WIDTH=720:TOLL=.12:JITTER=.04
done
