set -e
bash build.sh fur
for g in seeds short;do
 python3 runpost.py fur_$g $g .65 fur fur:MODE=2 fur:MODE=3:WIDTH=448:SEE=.8:CLOSE=.03 fur:MODE=4:WIDTH=848:DEG=14 fur:MODE=1:MIX=.9:SEE=.99:RECHECK=4:TOLL=.14:WIDTH=392 fur:MODE=3:MIX=1:DEG=14:RECHECK=1.8:WIDTH=800 dual:WIDTH=600:TOLL=.12:JITTER=.04
done
