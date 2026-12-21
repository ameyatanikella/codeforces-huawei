set -eu
D=research/experiments/meridian
export WORKERS=4 CLOCKED=1
python3 $D/quorum.py build & x=$!
python3 $D/joinlive.py build & y=$!
python3 $D/direct.py build
wait "$x"
wait "$y"
python3 $D/quorum.py run time2 kagu mr01 jointfast
python3 $D/quorum.py run time2 kagu@6 mr01@6 jointslow
python3 $D/audit.py jointAud traits36411:1,spread65317:1,ex:all,tests:all .4 0,1,2,4,8,16,32,64,80,96,128,196,320,512,611
python3 $D/audit.py directAud traits36411:1,spread65317:1,ex:all,tests:all .34 0,1,2,6,8,16,32,64,88,96,128,191,320,512,621
python3 $D/resume.py sprout1 sprout1ok
