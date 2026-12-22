#!/bin/bash
# quick look at where a width-10,000 run spends its instructions, per case
E=$1;shift;./bt.sh fb "$E" "$@"
