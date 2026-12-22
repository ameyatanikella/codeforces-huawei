from pathlib import Path
f=Path('../../results/analyses/v28_analysis.md')
s=f.read_text()
def inject(tag,new):
 global s
 if '\n'+tag+'\n'in s:s=s.replace('\n'+tag+'\n','\n'+new.strip()+'\n')
inject('MECHANISM','''
A second instrumented run used the normal search rules at two seconds on 25 local inputs. Tracking the actual search explains why the two new operators should be judged separately.

| Move used in a completed chain | Completions | Feasible to feasible, strictly better | New records |
|---|---:|---:|---:|
| Opposite end of the weak boundary | 120,423 | 1,245 | 44 |
| Rescue following position rejection | 71,024 | 626 | 14 |
| Empty slot, at least three agents | 301 | 11 | 0 |

A chain can use both of the first two moves. No record-count sum represents a causal gain. In particular, one early step on a single local instance contributed 9.11 of the 9.40 points recorded during opposite-end repair. Most of that step could also be recovered later by the baseline. The very low count for positions suggests that the real difficulty is simultaneously finding good links on both sides of a displaced agent. Preserving the interior links of a moved block has been much more productive.
''')
inject('DEFAULTS','''
## Full-time verification

The initial checks each timed 75 processes on the same set of 25 simulated inputs, including startup. A and B below are separate timed batches. Compare within a row because even repeated runs with the same random seed diverge when a clock controls the search. The intervals resample 25 input-level paired differences with replacement.

| Batch and candidate | v27b | Candidate | Paired change | 95% bootstrap interval |
|---|---:|---:|---:|---:|
| A · v28 | 912.65694 | 912.81129 | +0.15436 | [−0.155, +0.505] |
| B · v28b | 912.79874 | 912.54163 | −0.25711 | [−0.761, +0.236] |
ROWC

In the first full-time v28 run the cost term gained 0.629, the quality term gained 0.046 and risk lost 0.521. v28b also saved cost, worth 0.424, but gave back 0.499 from risk and 0.183 from quality. Even the sign of the risk contribution can change across input sets.

I then ran v27b, v28 and v28b together with the production timer and three random seeds. Each row uses exactly the same instances and seed across the three builds. All 225 orders passed and the slowest process took 4.932 seconds.

| Seed | v27b points | v28 change | v28b change |
|---|---:|---:|---:|
| 12345 | 912.46320 | +0.11006 | +0.12547 |
| 20264 | 912.43300 | +0.26566 | −0.10036 |
| 28183 | 912.70179 | +0.06758 | +0.17737 |
| Mean | 912.53266 | +0.14777 | +0.06749 |

For the comparison of v28 to v27b, 13 inputs improved on average, 6 declined and 6 tied. The paired 95% interval after averaging the seeds within each input is [−0.02531, +0.35632]. The v28b interval is [−0.19001, +0.35701]. Repeating the same local inputs helps measure run-to-run variability. The trials do not provide 75 independent samples of the hidden distribution.

FRESH
''')
inject('VERIFY','''
All three candidates were compiled locally with Apple Clang 21, C++20, -O3 and native ARM64 instructions. C++17 and C++23 syntax checks and a mock Windows timer check passed. The readable and compressed sources for each candidate produced identical normalized assembly on this machine. These checks cannot measure GNU compiler performance on a Windows judge. GNU G++20 is a reasonable first submission choice based on the confirmed v26b run. There is no demonstrated advantage for G++17 here.

Each build passed address and undefined-behavior sanitizer checks, including the rotation tests, 1,200 small dynamic-programming comparisons and 843 nested rearrangement checks. The separate parser and score checks compared 80 small cases against exact enumeration, including zero gains and tight budgets. The 240 results per check count the candidate and both controls. The additional smoke tests include the statement examples, one- and two-agent boundaries and several 500-agent families.

| Submission | Bytes with LF | Bytes with CRLF | SHA-256 prefix |
|---|---:|---:|---|
| v28.cpp | 64,786 | 64,957 | 7cf78af11745694c |
| v28b.cpp | 64,748 | 64,997 | c3104642b368c26d |
| v28c.cpp | 64,711 | 64,998 | 07b4e2bef45180fb |
''')
s=s.replace('It is a measure of the gap, not an implementable strategy.', 'That comparison uses hindsight and measures only the gap.').replace('A and B below are separate timed batches.', 'Each row is a separate timed batch.')
f.write_text(s)
