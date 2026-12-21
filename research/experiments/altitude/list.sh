set -eu
D=research/experiments/altitude
for tag in altitude updraft glide v39b v38_original sundial;do
 wc -lc versions/$tag.cpp
 shasum -a 256 versions/$tag.cpp
done
