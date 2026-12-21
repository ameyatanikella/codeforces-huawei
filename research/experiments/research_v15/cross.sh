set -e
clang++ -std=c++20 -O3 crossover.cpp -o crossover
echo 'instance,seed1,seed2,mode,shared,length,cycles,masks,paths,legal,better,base,best' > crossover.csv
for f in dev/*/*.in; do ./crossover "$(basename "$f" .in)" < "$f" >> crossover.csv; done
