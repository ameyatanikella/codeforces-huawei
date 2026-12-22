set -e
D=research/experiments/arcflow
python3 research/tools/cf_local.py run v38_original v36d research/experiments/v54/repeat38.cpp research/sources/former_names/solver_channel.cpp --inputs bin/cf_local/cases/s1217a --std 23 --tag channel100 --baseline v38_original -j 8 --no-control >$D/screen.log 2>&1 || { tail $D/screen.log;exit 1; }
python3 research/experiments/v65/report.py channel100
python3 research/experiments/v90/summary.py channel100
