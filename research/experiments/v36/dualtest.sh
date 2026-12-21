set -e
bash build.sh dual
for g in seeds short;do
python3 runpost.py dual_$g $g .68 dual dual:GAMMA=.4 dual:PC=.6:PD=.3:PW=.35 dual:ETA=.46:ROUNDS=6:PD=.04 dual:ETA=.25:ROUNDS=4:GAMMA=.29:TOLL=.08 dual:GAMMA=.56:TOLL=.08:PD=.36:PW=.35:ALPHA=.4 dual:ETA=.13:ROUNDS=2:FUTURE=.09
 done
