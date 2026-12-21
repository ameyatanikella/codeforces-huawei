#!/bin/bash
# usage: dev.sh TAG BIN "ENV=.." [cases-regex] -> bin/v92/TAG.csv ; cases at ROUTE_TL (default 2.0), 6 jobs
TAG=$1; BIN=$2; ENVS=$3; RX=${4:-_s00_}
D=/Users/ameya/Downloads/files; C=$D/bin/cf_local/cases/s1217a; S=$D/bin/scorer; O=$D/bin/v92
W=$(mktemp -d)
cat > $W/one.sh <<IN
#!/bin/bash
env ROUTE_TL=\${TLX:-2.0} $ENVS $BIN < $C/\$1.in > $W/\$1.out 2>$W/\$1.err
IN
chmod +x $W/one.sh
ls $C | grep -E "$RX" | sed 's/\.in$//' | xargs -P6 -n1 $W/one.sh
echo "case,points" > $O/$TAG.csv
for o in $W/*.out; do f=$(basename $o .out); echo "$f,$($S $C/$f.in $o | awk '/points/{print $2}')" >> $O/$TAG.csv; done
rm -rf $W
