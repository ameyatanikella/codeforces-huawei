set -eu
set -- localr1 frame1 harbor1 mesh1 paths1 chart1 field1 market1 trade1 market3 exchange4 forks1 volumes1 pair5 science1 mixing1 drift1
python3 poolstat.py adjusted v36 "$@"
python3 poolstat.py adjusted v27b "$@"
python3 poolstat.py v36 v27b "$@"
python3 poolstat.py 'market_graph:LIST=15:DUAL=.72:METRIC=.22:WEIGHT=0:BASE=.91' adjusted market3 exchange4 science1
