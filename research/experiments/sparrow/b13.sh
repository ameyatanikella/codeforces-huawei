set -eo pipefail
D=research/experiments/sparrow
B=bin/sparrow
bash "$D"/compile.sh crossbill crossbill_min cascade weave weaveLive thermo talon talon_min sweep
python3 "$D"/check.py crossbill && python3 "$D"/check.py talon
GROUP=bin/sparrow/broad REF=broad1 python3 "$D"/probe.py cascadeB cascade .44 0 1 2 4 8 17 32 64 81 128 129 256 273 513 642 1057 2049 4097 8193 16385 32849 65665
GROUP=bin/sparrow/broad REF=broad1 python3 "$D"/probe.py weaveB weave .29 65536 65537 65538 65540 65544 65548 65552 65556 65568 65572 65600 65664 65792 66048 66560 67588 71684 71680
arms='spinnaker spinnaker:r v36d v38_original v38_original:r rook_min swift_min lark_min crossbill_min talon_min forge:4128 forge:16 forge:545 relief:0 weaveLive:1 weaveLive:4 weaveLive:16 weaveLive:128 weaveLive:264 weaveLive:320 weaveLive:65604 weaveLive:8452'
SEED=821847 python3 "$D"/bench.py loomB @"$B"/broad 0 1.55 $arms
SEED=821847 python3 "$D"/bench.py loomX @"$B"/mixed 2 1.55 $arms
arms='spinnaker spinnaker:r v36d v38_original v38_original:r rook_min swift_min lark_min crossbill_min talon_min transport:0 transport:1 transport:2 transport:8 transport:16 transport:32 transport:64 transport:128 transport:256 transport:512 transport:2048 transport:4096 transport:8192 transport:16384 transport:32768 transport:49153 thermo:1 thermo:2 thermo:4 thermo:8 thermo:16 thermo:32 thermo:64 thermo:128 thermo:256 thermo:512 thermo:1024 thermo:2048 thermo:4096 thermo:8192 thermo:16384 thermo:32768 thermo:65536 thermo:131072 thermo:262144 thermo:524288 thermo:1048576 thermo:2097152 thermo:4194304'
SEED=391807 python3 "$D"/bench.py heatB @"$B"/broad 2 1.15 $arms
SEED=391807 python3 "$D"/bench.py heatX @"$B"/mixed 0 1.15 $arms

arms='spinnaker spinnaker:r v36d v38_original v38_original:r rook_min swift_min crossbill_min talon_min forge:16 forge:4128 sweep:1 sweep:2 sweep:4 sweep:8 sweep:16 sweep:32 sweep:64 sweep:128 sweep:256 sweep:512 sweep:1024 sweep:2048 sweep:4096 sweep:8192 sweep:16384 sweep:32768 sweep:65536 sweep:131072 sweep:262144'
SEED=719112 python3 "$D"/bench.py depthB @"$B"/broad 1 1.35 $arms
SEED=719112 python3 "$D"/bench.py depthX @"$B"/mixed 3 1.35 $arms
