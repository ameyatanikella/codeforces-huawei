set -eu
D=research/experiments/meridian
export WORKERS=6 CLOCKED=1
python3 $D/arctic.py build
python3 $D/audit.py arcAv traits36411:1,spread65317:1,tests:all,ex:all .38 0
python3 $D/audit.py arcBv traits36411:1,spread65317:1,tests:all,ex:all .38 0
python3 $D/panel.py arctic1 wide38681:0,dag4147:0 2.0 1537463 mr07 mr01 mr09 dunlin apexr1a apexr1a:r north0 north1 north2 arc1 arc2 arc3 arc4 arc7 arc8 arc10 arc11 arc19 joint:0 joint:8 joint:32 joint:512 direct:0 direct:1 direct:2 direct:4 direct:9 direct:32 direct:96 direct:256 direct:512
