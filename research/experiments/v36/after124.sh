#!/bin/bash
set -eu
cd "$(dirname "$0")"
source low_power_check.sh
export WORKERS=${WORKERS:-4}
bash next36.sh aftercm fold_study fieldstudy train121 slopes123 serial_d
