C=/Users/ameya/Downloads/files/bin/cf_local/cases/relay1_fresh; S=/private/tmp/claude-501/s/648241982013/scratchpad
one(){ F=$(ls $C/$1_s00*); env ${=3} STAT=1 $2 < $F > $S/ind_$1_$4.txt 2>/dev/null; echo "$1 $4 $(../../../bin/scorer $F $S/ind_$1_$4.txt | grep points)"; }
for f in $1; do
 one $f ./crowd_i "ROUTE_TL=1.1 ROUTE_RNG=1" crowd1 & one $f ./crowd_i "ROUTE_TL=1.1 ROUTE_RNG=2" crowd2 &
 for z in "1 .3 .02" "2 .8 .02" "3 2 .02"; do set -- ${=z}; one $f ./swift2 "IRATE=8e10 ROUTE_TL=1.1 ROUTE_RNG=$1 T0=$2 T1=$3 GOAL=.05" swift$1 & done; wait; done
