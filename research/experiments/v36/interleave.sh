set -eu
bash build.sh interleave skipgrid
WORKERS=5 python3 bench.py isles2 1.92 trial0,trial1,wave1 stages rolling vstar skipgrid skipgrid:BEG=.13:ROWS=1930:WT=1:GRID=0111110011110201211201 interleave:WT=.86:GRID=1122110011110112212201 interleave:PAIR=4:GLOBE=.72:BREADTH=.49:GRID=0111110011110201211201 interleave:WT=1:BEG=.21:ROWS=1560 interleave:WT=.79:BEG=.19:ROWS=1850:LEN=114:GRID=0120111011020202110112
python3 stats.py isles2.csv
SHORT=1 python3 strata.py isles2 skipgrid
SHORT=1 python3 strata.py isles2 interleave
