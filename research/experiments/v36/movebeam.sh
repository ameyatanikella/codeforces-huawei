set -eu
bash build.sh movebeam
for x in seeds short; do
 python3 runpost.py movebeam_${x} ${x} .83 movebeam movebeam:WIDTH=312:HEAT=.048:STICK=1:KICK=1:RADIUS=3:CYCLE=3:PIVOT=.87 movebeam:WIDTH=1104:HEAT=.032:PASS=.4:RADIUS=2.4:DEG=16:STICK=1 movebeam:WIDTH=384:HEAT=.085:RADIUS=2:CYCLE=2:STICK=1:PASS=-.7:BOUND=0:RESET=10 movebeam:WIDTH=790:HEAT=.047:STICK=1:RADIUS=4.7:PUSH=1.05:TOLL=.12:DEG=15 movebeam:PIVOT=0 dual:WIDTH=850:TOLL=.12:DEG=14:JITTER=.038
done
