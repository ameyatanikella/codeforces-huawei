set -eo pipefail
D=research/experiments/sparrow
if bash "$D"/carve_start.sh >bin/sparrow/carve_start.log 2>&1; then
 echo "Carve pilot complete"
else
 tail -12 bin/sparrow/carve_start.log
fi
if bash "$D"/hourglass_start.sh >bin/sparrow/hourglass_start.log 2>&1; then
 echo "Profile complete"
else
 tail -16 bin/sparrow/hourglass_start.log
fi
if bash "$D"/pentad_start.sh >bin/sparrow/pentad_fix.log 2>&1; then
 echo "Pentad pilot complete"
else
 tail -16 bin/sparrow/pentad_fix.log
fi
if bash "$D"/solstice_start.sh >bin/sparrow/solstice_start.log 2>&1; then
 echo "First sibling panel complete"
else
 tail -16 bin/sparrow/solstice_start.log
fi
python3 -u "$D"/cordage_design.py build
python3 -u "$D"/external_work.py build
python3 -u "$D"/external_work.py run
