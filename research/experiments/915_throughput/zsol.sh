c=$1; s=$2; tl=$3; H=/Users/ameya/Downloads/files/bin/cf_local/cases
ROUTE_RNG=$((9001+s*977)) ROUTE_TL=$tl SCM=1 ./g_hyb3s < $H/zT/$c.in > zsol/$c.$tl.$s
