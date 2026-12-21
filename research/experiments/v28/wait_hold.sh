set -eu
until [ -s terms_c.log ];do sleep 2;done
bash holdout.sh >holdout.log 2>&1
