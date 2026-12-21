set -eu
D=research/experiments/meridian
export WORKERS=4 CLOCKED=1
PYTHONPATH=$D python3 -c "from north import *;from cpu import *;z=source();cpumany(published(['apexr1a'])|{'north0':fixed(z),'north1':corrected(z,1),'north2':corrected(z,2)})"
python3 $D/panel.py north1 traits36411:2,tough70891:2 3.6 194155823 apexr1a apexr1a:r north0 north1 north2 mr07 dunlin
