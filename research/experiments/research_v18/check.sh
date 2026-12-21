set -eu
CXX="${CXX:-clang++}"
for target in solver_v17_submit solver_v18 solver_v18_submit; do
 "$CXX" -Wall -Wextra -Wpedantic -O3 -std=c++20 ../$target.cpp -o $target
done
for extra in '' '-DMOCK_WIN';do
 for name in solver_v18 solver_v18_submit; do
   "$CXX" -std=c++20 -O3 -S $extra ../$name.cpp -o - | sed -E 's/solver_v18_submit/solver_v18/g;s/[[:space:]]+/ /g' > $name.s
 done
 cmp solver_v18.s solver_v18_submit.s
done
sed 's/^#ifdef _WIN32/#if 1/' ../solver_v18_submit.cpp | "$CXX" -std=c++20 -fsyntax-only -DMOCK_WIN -fms-extensions -fdeclspec -Wno-ignored-attributes -x c++ -
"$CXX" -std=c++20 -O1 -fsanitize=address,undefined -fno-sanitize-recover=all ../solver_v18.cpp -o safe
