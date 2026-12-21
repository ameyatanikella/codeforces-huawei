set -eu
D=research/experiments/meridian
B=bin/meridian
bash $D/controls.sh & pid=$!
python3 $D/build.py
wait "$pid"
for v in kagu v36d v38_original dunlin meter; do
 ROUTE_TL=.08 "$B/$v" < research/tests/ex/ex1.in > "$B/$v.warm" 2> "$B/$v.log"
 "$B/scorer" research/tests/ex/ex1.in "$B/$v.warm" | tail -1
done
WORKERS=8 python3 $D/panel.py time1 canyon:2,lagoon:2 2.0 70123527 kagu@.66 kagu@6 dunlin meter
python3 $D/trajectory.py time1
