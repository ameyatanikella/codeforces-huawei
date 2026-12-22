# GCC search experiments against hyb3b2

Baseline [403136245](https://codeforces.com/contest/2291/submission/403136245) scored 914.259 displayed. The local source is hyb3b.cpp in this directory. Its packed form is identical to versions/compact/hyb3b2.cpp apart from the trailing //2 comment, and 52,565 preprocessed C++ tokens matched the readable solver after reversing the name map. Tests use GNU GCC 16.2, -O2 -std=c++23, a process CPU clock substituted by clock22.py, ROUTE_RNG=12345, and the independent scorer. The same seed makes repeats a measure of timing variation. Mac CPU seconds do not directly predict judge throughput.

Changes below are sums over **only the families tested**, giving each family equal weight and each input within its family equal weight. The panels differ, so the rows cannot be added or used as 25-case projections. Exploratory comparisons selected from several variants are optimistic.

| Search change | Initial sum | Follow-up sum | Data |
|---|---:|---:|---|
| Forward and reverse beams with recombination where both paths have compatible prefixes | +0.094 | −0.009 | twins23.csv, twinMore23.csv |
| Allow an unfavorable rotation when a single weak join explains the loss | +0.038 | | hingeDev23.csv, few |
| Restart each cooling interval from its strongest penalized state | +0.082 | −0.084 | raftDev23.csv, raftExtra23.csv, cold |
| Discount prefixes that have already used the two best predicted successor choices | +0.026 | | aheadDev23.csv, lean |
| Apply half of a five-cut move and pay for the other half through a repair chain | +0.131 | +0.030 | spanDev23.csv, spanExt23.csv, med |
| Retain more distinct historical routes by penalizing overlap | +0.085 | | strataDev23.csv, novel |
| Keep both sides of the five-cut move available for later repairs, triple proposal frequency | +0.119 | −0.023 | bridgeDev23.csv, bridgeRep23.csv, often |
| Seed from 18 legal greedy constructions at different cost weights | −0.123 | | poolDev23.csv, cold |

The bridge follow-up uses the mean of two control runs. The five-cut change with a moderate initial loss allowance was the most consistent candidate on the development inputs. Its combined development estimate was +0.0680, SE 0.0476, over eight families. The next check froze this rule at a loss allowance of 0.58 times the solver's edge scale and enabled it only when the constructive beam had not supplied a warm start. This prevents deliberately changing the strategy on the beam families. The small amount of removed dead code may still affect compiler layout.

## Independent check

The fresh panel uses seed 775319 with four instances per family. The test covers p02, p04, p06, p08, p10, p11, p17 and p23, the eight development families of the moderate variant. The other generated inputs remain unused. No score from the new panel was used to change the candidate. Two runs of each solver were interleaved on each input. A positive lower bound on the paired 95% bootstrap interval and positive means on both repetitions are required before a broader screen. The interval resamples inputs within family, treating the average over two repeats as one observation.

Run from research/experiments/915_throughput. These are experimental files only.

```sh
python3 fresh23.py
python3 span23.py
python3 confirm23.py
for f in hyb3b confirm23; do
  python3 clock22.py "$f"
  g++-16 -O2 -std=c++23 "${f}_cpu.cpp" -o "${f}_cpu"
done
python3 dec22.py gate23_r p02,p04,p06,p08,p10,p11,p17,p23 newsearch23 1 5 'base|./hyb3b_cpu||2' 'cand|./confirm23_cpu||2' 'rep|./hyb3b_cpu||2' 'cand2|./confirm23_cpu||2'
python3 validate23.py gate23_r
```

## Decision

**Hold.** The 32 fresh paired inputs in gate23.csv gave 19 wins and 13 losses. The two paired repetitions scored −0.0744 and +0.1230 over the eight families. Their mean was +0.02426 (SE 0.07084). The paired 95% bootstrap interval from 20,000 draws was [−0.08988, +0.14937]. Neither the interval nor the repeats establish an improvement.

All 1,386 outputs in the 13 CSV files reported here passed the independent scorer. The total includes controls, repetitions, and multiple exploratory strategies on the same inputs. No version was published to versions/ or submitted in this round.
