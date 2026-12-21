set -eu
bash build.sh coverage
python3 coverdata.py mesh1 fabric: coast1 faster2 fresh1 echo1
python3 coverdata.py trace3 spectra:PAST=2.7 faster2 grid2 ucb1
