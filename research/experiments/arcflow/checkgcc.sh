set -eu
for image in 82549aa8f90a 1a329d91cbe1; do
 docker run --rm --network none --platform linux/amd64 -i "$image" sh -ec 'cat >/tmp/channel.cpp;v=$(g++ -dumpfullversion);for standard in 20 23;do g++ -std=c++$standard -O2 /tmp/channel.cpp -o /tmp/channel && echo "$v G++$standard passed" || exit 1;done' < versions/compact/channel.cpp &
 jobs_to_check="${jobs_to_check:-} $!"
done
for j in $jobs_to_check;do wait "$j";done
