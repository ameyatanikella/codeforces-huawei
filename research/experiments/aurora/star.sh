set -e
d=research/experiments/aurora
bash $d/build.sh memtest memory aurora
python3 $d/bench.py star1 bin/stride/sky 3 1.8 aurora:aurorap mem:memtest gap:memtest,SAMPLE=4096,WIDTH=2,MSTART=.35,MIN=4 first:memtest,SAMPLE=256,MIN=0,MSTART=.54 mid:memtest,SAMPLE=8192,MIN=5,MSTART=.32
