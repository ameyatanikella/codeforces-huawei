set -eu
D=research/experiments/oriel915
python3 $D/bench.py memory1 'shared32567:0,tough70891:0,spread65317:1,high611413:2' 2.11 kagu dunlin lean retrace:1 retrace:17 'retrace:53+W=1' 'retrace:6+W=2+NEXT=20' 'scent:3+SH=3' 'scent:3+SH=7+DEPTH=8+MASS=.04' 'scent:36+RANK=.35' 'scent:67+DEPTH=6' 'scent:8+BONUS=.067' scent:16 focus:1 focus:7 focus:15 'focus:19+EXTRA=.16' focus:197
python3 $D/compare.py memory1
