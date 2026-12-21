set -eo pipefail
D=research/experiments/sparrow
B=bin/sparrow
bash "$D"/compile.sh lark lark_min forge rake relief relay relayLive mosaic
python3 "$D"/check.py lark
GROUP=bin/sparrow/broad REF=broad1 python3 "$D"/probe.py relayB2 relay .33 32768 32769 32770 32784 36928 36945 36864 36880 37889 40960 41473 33424
GROUP=bin/sparrow/broad REF=broad1 python3 "$D"/probe.py mosaicB mosaic .45 131072 131073 131074 131076 131080 131088 131104 131136 131328 133120 135168 139264 163840 196608
GROUP=bin/sparrow/mixed REF=mix1 python3 "$D"/probe.py mosaicX mosaic .32 131072 131074 131076 131088 131328 135168 163840
arms='spinnaker spinnaker:r v36d v38_original v38_original:r rook_min swift_min finch_min lark_min kite:43 echo:5 relayLive:32768 relayLive:65536 relayLive:131328 relayLive:256 relayLive:336 relayLive:17'
SEED=715381 python3 "$D"/bench.py relayX @"$B"/mixed 0 1.75 $arms
SEED=715381 python3 "$D"/bench.py relayW @"$B"/broad 2 1.75 $arms
arms='spinnaker spinnaker:r v36d v38_original v38_original:r rook_min swift_min lark_min forge:1 forge:3 forge:16 forge:33 forge:49 forge:57 forge:64 forge:128 forge:256 forge:545 forge:1057 forge:4128 forge:8225 rake:0 rake:1 rake:4 rake:10 rake:16 rake:64 rake:128 rake:513 rake:1024 rake:2049 rake:4096 rake:8192 rake:16384 relief:0 relief:1 relief:2 relief:16 relief:32 relief:129 relief:256 relief:512 relief:1024'
SEED=385715 python3 "$D"/bench.py toolB @"$B"/broad 1 1.2 $arms
SEED=385715 python3 "$D"/bench.py toolX @"$B"/mixed 3 1.2 $arms
