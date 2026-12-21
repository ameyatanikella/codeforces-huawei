set -eu
D=research/experiments/meridian
export WORKERS=4 CLOCKED=1
python3 $D/diagnose.py build & x=$!
python3 $D/ribtest.py build & y=$!
python3 $D/twins.py build
wait "$x"
wait "$y"
python3 $D/arctic.py build
python3 $D/audit.py arcAv traits36411:1,spread65317:1,tests:all,ex:all .38 0
python3 $D/audit.py arcBv traits36411:1,spread65317:1,tests:all,ex:all .38 0
python3 $D/audit.py twinsAud traits36411:1,spread65317:1,tests:all,ex:all .38 0,1,2,4,8,16,32,40,64,128,132,135,256,273,423
python3 $D/gatestat.py >$D/gateStats.txt
python3 $D/ribtest.py gather dag4147:1:0:11,tough70891:2:0:11,spread65317:0:0:8 >$D/ribout.txt
python3 $D/panel.py arctic1 wide38681:0,dag4147:0 2.0 1537463 mr07 mr01 mr09 dunlin apexr1a north0 north1 arc1 arc2 arc3 arc4 arc7 arc8 arc10 arc11 arc19 joint:8 direct:0 direct:2 direct:9 direct:96 direct:256 direct:512 twins:0 twins:1 twins:16 twins:32 twins:64 twins:129 twins:272
