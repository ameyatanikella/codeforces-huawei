set -eu
D=research/experiments/meridian
python3 $D/ports.py build
python3 $D/audit.py portsAud wide38681:2,dag4147:2,tests:all,ex:all .3 0,1,2,4,8,16,25,32,76
WORKERS=8 python3 $D/panel.py ports1 tough70891:1,dag4147:1,thin37282:1,wide38681:1 2.0 535473 ports:0 ports:1 ports:2 ports:9 ports:21 ports:25 ports:65 bridge:3 crossingB:0 crossingS:0 survey:0 mr01 dunlin pricing:0 rprof
