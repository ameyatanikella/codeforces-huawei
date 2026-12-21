set -eo pipefail
D=research/experiments/sparrow
B=bin/sparrow
bash "$D"/compile.sh balance balancecheck tunnel auction compass joint graft veil triangle || exit 1; bash "$D"/compile.sh harrier harrier_min oriole oriole_min weft island latitude loom_recheck strand
python3 "$D"/check.py harrier && python3 "$D"/check.py oriole && python3 "$D"/outlook_fit.py outlookB outlookX >"$B"/outlook2.fit
base='spinnaker spinnaker:r v36d v38_original v38_original:r hawk_min kestrel_min kestrel_min:r osprey_min shrike_min goshawk_min peregrine_min harrier_min oriole_min'
SEED=917412 PANEL=1,3,5,7,10,12,16,20,22,25 python3 "$D"/bench.py seamCheck @"$B"/broad 2 .62 $base graft:65537 graft:98305 graft:69633 veil:0 veil:1245200 strand:2 strand:6 strand:2066 triangle:196618 triangle:418817
SEED=442193 python3 "$D"/bench.py horizon1 @"$B"/indigo 01 2.41 $base goshawk_min:r harrier_min:r oriole_min:r
arms="$base latitude:0 latitude:1 latitude:2 latitude:3 latitude:4 latitude:5 latitude:6 latitude:7 latitude:8 latitude:9 latitude:10 latitude:11 latitude:12 latitude:13 latitude:14 latitude:15 latitude:16 latitude:17 latitude:18 latitude:19 latitude:20 latitude:21 latitude:22 latitude:23 latitude:24 latitude:25 latitude:26 latitude:27 latitude:28 latitude:29"
SEED=468507 python3 "$D"/bench.py latB @"$B"/broad 0 1.54 $arms
SEED=468507 python3 "$D"/bench.py latX @"$B"/mixed 3 1.54 $arms
arms="$base weft:131072 weft:1 weft:2 weft:4 weft:8 weft:16 weft:32 weft:64 weft:128 weft:256 weft:512 weft:1024 weft:2048 weft:4096 weft:8192 weft:16384 weft:32768 weft:65536 weft:262144 weft:20 weft:21 weft:33 weft:144 weft:2052 weft:8196 weft:8224 weft:16388 weft:16416 weft:32772 weft:262160"
SEED=379912 python3 "$D"/bench.py weftB @"$B"/broad 1 1.6 $arms
SEED=379912 python3 "$D"/bench.py weftX @"$B"/mixed 1 1.6 $arms
arms="$base island:262144 island:1 island:2 island:4 island:8 island:16 island:32 island:64 island:128 island:256 island:512 island:1024 island:2048 island:4096 island:8192 island:16384 island:32768 island:65536 island:524288 island:1048576 island:4194304 island:260 island:263168 island:262208 island:262272 island:294912 island:327680 island:4259840 island:4227072 island:557056 island:2162688 island:163840 island:529472 island:262148"
SEED=311476 python3 "$D"/bench.py islandB @"$B"/broad 2 1.65 $arms
SEED=311476 python3 "$D"/bench.py islandX @"$B"/mixed 2 1.65 $arms
arms="$base veil:0 veil:1 veil:2 veil:4 veil:8 veil:16 veil:32 veil:64 veil:128 veil:256 veil:512 veil:1024 veil:2048 veil:4096 veil:8192 veil:16384 veil:32768 veil:65536 veil:131072 veil:262144 veil:524288 veil:1048576 veil:2097152 veil:272 veil:32784 veil:65552 veil:131088 veil:262160 veil:524304 veil:1048592"
SEED=683031 python3 "$D"/bench.py veilB @"$B"/broad 0 1.52 $arms
SEED=683031 python3 "$D"/bench.py veilX @"$B"/mixed 3 1.52 $arms
