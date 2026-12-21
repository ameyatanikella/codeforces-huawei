D=research/experiments/meridian
for p in mr36 mr37 mr41 mr42; do
 python3 $D/release3.py "$p" >$D/build_$p.log 2>&1 &
done
wait
for p in mr36 mr37 mr41 mr42; do echo "$p";tail -4 $D/build_$p.log|cut -c1-112;done
