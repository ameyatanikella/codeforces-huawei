set -eo pipefail
D=research/experiments/sparrow
B=bin/sparrow
{ python3 "$D"/falcon.py 63 1023 && python3 "$D"/incline.py && bash "$D"/compile.sh loom_compare escrow incline ember falcon falcon_min eagle eagle_min nest && bash "$D"/compile.sh ford beaconStats rhythm rhythmH && FORDTEST=1 "$B"/ford; } || exit 1
{ python3 "$D"/check.py falcon && python3 "$D"/check.py eagle && python3 "$D"/lexcmp.py falcon eagle && python3 "$D"/heath.py 3482981 4 heath && python3 "$D"/alpine.py 5114219 4 alpine && python3 "$D"/loomcheck.py; } || exit 1
base='harrier_min harrier_min:r spinnaker spinnaker:r v36d v38_original v38_original:r hawk_min kestrel_min kestrel_min:r osprey_min shrike_min goshawk_min peregrine_min oriole_min siskin_min linnet_min falcon_min eagle_min'
GROUP="$B"/broad REF=originB ARM=harrier_min python3 "$D"/probe.py nestB nest .20 32768 32769 32770 32772 32776 32784 32800 32832 32896 33024 33280 33792 34816 36864 40960 49152 98304 163840
GROUP="$B"/mixed REF=originX ARM=harrier_min python3 "$D"/probe.py nestX nest .20 0 1 2 4 8 16 32 64 128 256 512 1024 2048 4096 8192 16384 65536 131072
GROUP="$B"/broad REF=originB ARM=harrier_min python3 "$D"/probe.py fordB ford .196 32768 32769 32770 32772 32776 32784 32800 32832 32896 33024 33280 33794 34818 36866 36865 32834
GROUP="$B"/mixed REF=originX ARM=harrier_min python3 "$D"/probe.py fordX ford .196 0 1 2 4 8 16 32 64 128 256 512 1026 2050 4098 4097 66
SEED=270344 python3 "$D"/bench.py emberB @"$B"/broad 2 1.73 $base ember
SEED=270344 python3 "$D"/bench.py emberX @"$B"/mixed 3 1.73 $base ember
v="$base incline:4 incline:8 falcon_min:r eagle_min:r peregrine_min:r aim:7 aimH:7 aimH:255 aim:255 aim:31 aim:1023 aimH:63 aim:511 aimH:511 rhythm:1 rhythm:2 rhythm:6 rhythmH:1 rhythmH:2 rhythmH:6 island:1048576 island:262144"
q="$base beaconStats:0 beaconStats:1 beaconStats:2 beaconStats:3 beaconStats:4 beaconStats:6 beaconStats:8 beaconStats:144 beaconStats:20 beaconStats:113 beaconStats:51 beaconStats:80 beaconStats:18 beaconStats:53 beaconStats:65538 beaconStats:66562 beaconStats:69634 beaconStats:131074 beaconStats:262146 beaconStats:524290 beaconStats:4194308 beaconStats:8388610"
PANEL=1,4,7,10,13,16,19,22,25 SEED=241853 python3 "$D"/bench.py glowB @"$B"/broad 0 1.42 $q
PANEL=2,5,8,11,14,17,20,23,24 SEED=241853 python3 "$D"/bench.py glowX @"$B"/mixed 1 1.42 $q
SEED=873273 python3 "$D"/bench.py studyAlpine @"$B"/alpine 01 2.4 $v
SEED=591184 python3 "$D"/bench.py studyIndigo @"$B"/indigo 23 2.43 $v
SEED=283663 python3 "$D"/bench.py blinkA @"$B"/indigo 0 1.83 $base blink:8 blink:0 blink:1 blink:2 blink:3 blink:4 blink:5 blink:6 blink:7 blink:12
arms="$base aim:7 aimH:7 incline:0 incline:1 incline:2 incline:3 incline:4 incline:5 incline:6 incline:7 incline:8 incline:9 incline:10 incline:11 incline:16 incline:32 incline:64 incline:128 incline:256 incline:512 incline:1024 incline:2048 incline:4096 incline:8192 incline:16384 incline:32768 incline:65536 incline:131072 incline:262144 incline:524288 incline:1048576 incline:20 incline:36 incline:40 incline:72 incline:132 incline:260 incline:8200 incline:16392 incline:32772 incline:65540 incline:131076 incline:524292"
SEED=372219 python3 "$D"/bench.py inclineB @"$B"/broad 2 1.61 $arms
SEED=372219 python3 "$D"/bench.py inclineX @"$B"/mixed 1 1.61 $arms
