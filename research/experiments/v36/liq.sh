set -eu
bash build.sh liquid
WORKERS=7 python3 bench.py liq1 1.38 study0,study1 slim liquid liquid:SOFT=.30:ELASTIC=.45:FADE=.69 liquid:SOFT=.66:ELASTIC=.96:FADE=.55 liquid:FORM=1:SOFT=.22:ELASTIC=.9:FADE=.56 liquid:FORM=3:ELASTIC=.48:FADE=.54 liquid:FORM=4:SOFT=.21:ELASTIC=.5:FADE=.52
python3 stats.py liq1.csv
