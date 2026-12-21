set -eu
python3 mentorprep.py
bash build.sh mentor
python3 mentorrun.py mentor1 mentor ordinary full:SCATTER=0:SPAN=158 sparse:SCATTER=1:SPAN=91 more:SCATTER=1:SPAN=156:CAP=8:DEG=23
