set -e
bash build.sh jump
for g in seeds short;do
 python3 runpost.py jump_$g $g .68 jump jump:WIDTH=132:LATE=.005:DEG=12:LEN=75:SUB=.1 jump:WIDTH=24:LEN=54:DEP=7:EXT=12:DEG=8 jump:WIDTH=140:DEP=12:CHECK=0:LCOST=.004:LATE=.003 jump:WIDTH=32:LEN=80:BRIDGE=2:SUB=.24:TOLL=.25 jump:WIDTH=100:EXT=70:DEP=11:LATE=0:LCOST=.001:JITTER=.03
done
