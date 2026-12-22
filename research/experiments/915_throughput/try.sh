# usage: try.sh FAMS TL "ENV..." "ENV..." ; prints points per setting (swift) and crowd
C=/Users/ameya/Downloads/files/bin/cf_local/cases/${PANEL:-relay1_fresh}; S=/private/tmp/claude-501/s/648241982013/scratchpad
fams=$1; export ROUTE_TL=$2; shift 2
for f in ${=fams}; do F=$(ls $C/${f}_s0${SIB:-0}*); i=0
 for x in "$@"; do i=$((i+1)); ( env STAT=1 ${=x} ${BIN:-./swift} < $F > $S/t_$f$i.txt 2>$S/t_$f$i.err; echo "$f [$x] $(../../../bin/scorer $F $S/t_$f$i.txt | grep -E 'points|valid' | tr '\n' ' ') $(tail -1 $S/t_$f$i.err)" ) & done
 [ -z "$NOC" ] && ( ./crowd_i < $F > $S/t_$f.c 2>/dev/null; echo "$f crowd $(../../../bin/scorer $F $S/t_$f.c | grep points)") & wait; done
