set -e
bash build.sh flexband
for g in seeds short;do
python3 runpost.py fb_$g $g .66 flexband flexband:PREMIUM=.042:PROB=.1:AMP=.28 flexband:METHOD=2:AMP=.085 flexband:PROB=.33:AMP=.26:METHOD=3 flexband:METHOD=0:PREMIUM=.078:TOLL=.07 flexband:METHOD=0:LOCK=1:PROB=.02:AMP=.16 flexband:METHOD=0:TOLL=.12:JITTER=.034
 done
