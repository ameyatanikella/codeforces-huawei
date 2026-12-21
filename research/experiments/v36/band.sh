set -e
bash build.sh band
for g in seeds short; do
 python3 runpost.py band_$g $g .74 band band:GROUP=1:WIDTH=700:ALPHA=.24 band:GROUP=4:WIDTH=990:ALPHA=.35:TILT=.4 band:GROUP=3:FUTURE=.25:WIDTH=850:ALPHA=.4 band:GROUP=1:DR=1:WIDTH=512:ALPHA=.2:SUB=.045 band:GROUP=1:DR=0:WIDTH=512:ALPHA=.2
done
