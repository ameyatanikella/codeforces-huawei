set -eu
bash build.sh field
WORKERS=6 python3 benchb.py field1 1.806 study0,probe0,wave3 stages adjusted field:FIELD=0 field field:FIELD=2:BON=4.5 field:FIELD=3:LENGTH=16384:BON=3.4 field:FIELD=4:SIZE=8:BON=2.24 field:FIELD=5:ON=.46:SIZE=10 field:FIELD=1:SIZE=24:BON=4.5:DUTY=.63 field:FIELD=2:SIZE=44:BON=1.4:DUTY=.48
python3 stats.py field1.csv
python3 meters.py field1 BIAS
SHORT=1 python3 strata.py field1 field
python3 totals.py field1
