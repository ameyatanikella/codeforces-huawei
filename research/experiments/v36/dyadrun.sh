set -eu
bash build.sh dyad
for g in seeds short tiny; do
 python3 runpost.py dyad_${g} ${g} .068 dyad dyad:LEN=4:EPS=.42:SHEAR=.2 dyad:LEN=14:EPS=.12:SHEAR=.035
done
