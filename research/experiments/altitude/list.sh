set -eu
D=research/experiments/altitude
for tag in altitude updraft glide v39b v38_original sundial;do
 wc -lc versions/compact/$tag.cpp
 shasum -a 256 versions/compact/$tag.cpp
done
