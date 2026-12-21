set -eu
bash build.sh glued gluedmeet
python3 historypost.py group1 snapshots .27 glued glued:LOCK=.81:FUZZ=.09:QUOTA=.42:MARGIN=.1:TOLL=.135:DEG=17 glued:LOCK=.9:FUZZ=.03:QUOTA=.44:STAT=1:STAY=2:DEG=16 glued:LOCK=.87:FUZZ=.14:QUOTA=.65:STAT=3:STAY=1.8:DEG=14 gluedmeet:WIDTH=410:DEG=16:QUOTA=.44:FUZZ=.09 gluedmeet:DO=0:WIDTH=410:DEG=16 hist:WIDTH=570:DEG=18:MARGIN=.09:BINS=140:TOLL=.156 hist:WIDTH=988:DEG=15:TOLL=.13:JITTER=.031
