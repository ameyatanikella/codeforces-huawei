set -eu
until [ -s terms_b.log ] && [ -s weave_test.log ];do sleep 1;done
python3 scale.py >scale.log 2>&1
