set -eu
bash build.sh posterior
WORKERS=6 python3 benchb.py support1 1.883 study2,hollow0,raven1 adjusted stages posterior posterior:FIT=3:COMBINE=.42:PUSH=.25 posterior:FIT=6:COMBINE=.91:PUSH=.46:USED=.35 posterior:FIT=1:RENEW=1:PUSH=.56:COMBINE=.53 posterior:FIT=7:COMBINE=.43:PUSH=.52 posterior:FIT=2:PUSH=0:USED=0:COMBINE=.5 posterior:FIT=2:PUSH=-.24:RENEW=0 posterior:FIT=3:PUSH=.37:HEAT=.83:INTERVAL=.21
python3 stats.py support1.csv
python3 rates2.py support1
python3 meters.py support1 DISTR
SHORT=1 python3 strata.py support1 posterior
