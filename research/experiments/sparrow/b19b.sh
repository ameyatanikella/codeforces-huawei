set -eo pipefail
D=research/experiments/sparrow
B=bin/sparrow
{ python3 "$D"/siskin.py siskin 510 && python3 "$D"/siskin.py linnet 548 && bash "$D"/compile.sh estuary hop pedigree siskin siskin_min linnet linnet_min blink ladder && bash "$D"/compile.sh beacon aim aimH zipper ziptest; } || exit 1
{ python3 "$D"/check.py siskin && python3 "$D"/check.py linnet && python3 "$D"/lexcmp.py siskin linnet && g++-16 -std=c++23 -march=native -O3 "$D"/stairs.cpp -o "$B"/stairs; } || exit 1
base='spinnaker spinnaker:r v36d v38_original v38_original:r hawk_min kestrel_min kestrel_min:r osprey_min shrike_min goshawk_min peregrine_min harrier_min oriole_min siskin_min linnet_min'
SEED=116243 PANEL=1,3,4,6,9,11,12,15,17,20,22,24 python3 "$D"/bench.py hopTest @"$B"/mixed 0 .75 $base hop:32768 hop:32785 hop:32778 hop:32784 hop:32848 blink:32768 blink:32772 blink:32775
python3 "$D"/ziptest.py zindigo indigo horizon1 32768 32769 32770 32772 32776 64 544 530 1042 128 256 16 32 4112 8194 2114 2 10240
SEED=295411 python3 "$D"/bench.py originB @"$B"/broad 2 1.86 $base pedigree
SEED=295411 python3 "$D"/bench.py originX @"$B"/mixed 3 1.86 $base pedigree
python3 "$D"/origin.py originB originX >"$B"/origin.fit
bash "$D"/trainladder.sh
arms="$base latitude:0 latitude:1 latitude:2 latitude:3 latitude:4 latitude:5 latitude:6 latitude:7 latitude:8 latitude:9 latitude:10 latitude:11 latitude:12 latitude:13 latitude:14 latitude:15 latitude:16 latitude:17 latitude:18 latitude:19 latitude:20 latitude:21 latitude:22 latitude:23 latitude:24 latitude:25 latitude:26 latitude:27 latitude:28 latitude:29"
SEED=666345 python3 "$D"/bench.py latI @"$B"/indigo 1 1.94 $arms
arms="$base aim:0 aim:1 aim:2 aim:4 aim:8 aim:16 aim:32 aim:64 aim:128 aim:256 aim:512 aim:3 aim:7 aim:15 aim:31 aim:63 aim:127 aim:255 aim:511 aim:1023 aim:775 aim:519 aim:263 aimH:0 aimH:1 aimH:2 aimH:4 aimH:8 aimH:16 aimH:32 aimH:64 aimH:128 aimH:256 aimH:512 aimH:3 aimH:7 aimH:15 aimH:31 aimH:63 aimH:127 aimH:255 aimH:511 aimH:1023 aimH:775 aimH:519 aimH:263"
SEED=310493 python3 "$D"/bench.py aimB @"$B"/broad 1 1.77 $arms
SEED=310493 python3 "$D"/bench.py aimX @"$B"/mixed 2 1.77 $arms
arms="$base beacon:0 beacon:1 beacon:2 beacon:3 beacon:4 beacon:5 beacon:6 beacon:8 beacon:144 beacon:20 beacon:113 beacon:51 beacon:80 beacon:18 beacon:177 beacon:53 beacon:65538 beacon:66050 beacon:66562 beacon:67586 beacon:69634 beacon:73730 beacon:81922 beacon:98306 beacon:131074 beacon:135170 beacon:139266 beacon:147458 beacon:163842 beacon:262146 beacon:524290 beacon:1048580 beacon:2097156 beacon:4194308 beacon:8388610 beacon:16777218 beacon:33554434 beacon:67108866"
SEED=241853 python3 "$D"/bench.py beaconB @"$B"/broad 0 1.42 $arms
SEED=241853 python3 "$D"/bench.py beaconX @"$B"/mixed 1 1.42 $arms
