# Follow-up toward 914.977

The target is the displayed Codeforces result for one build. The initial 914.977 figure came from choosing the strongest per-test result across 367 past runs, an offline comparison that cannot be submitted.

[Policy](https://codeforces.com/contest/2291/submission/403117396) scored 913.886 and used at most 4750 ms and 60504 KB. Policy combines Crowd's archive with Loop's feedback. Across the earlier combo and repeatcombo data and the two new independent panels, it gained 0.154 per 25 with a profile bootstrap interval from −0.027 to 0.357. Omitting the strongest profile left a difference of +0.099. Its median iteration count was 1.2% lower. The first 50 cases gained 0.124 and the new 50 gained 0.184.

Prefer compares feasible first-level chain completions before committing. It rewards previously unseen links. Its +0.275 screening result fell to +0.059 after dropping the strongest profile. Two new panels produced −0.037 together. The solver spent about 4% of its iteration budget on the extra checks.

The defect panel tests whether shifting effort away from repeatedly failed edges makes other repairs accessible. None of the four policies improved the average. The distinct panel changes how a backup continuation is chosen when the best branch fails. Reversecut discourages repeating the same side. The auction panel prices contested destinations across three successive partial assignments. This creates alternative sets of compatible proposal links. The original feasibility and score checks still apply. See pairedcuts for the independent comparison.

## Inputs

The same scorer, two controls, randomized order, and profile-level analysis described in README.md apply. All runs in this follow-up are separate from the original 800-case audit. The compare panel uses two workers. Other instrumented panels use three workers each. Some panels overlap, which introduces timing noise.

| Generator directory | Seed | Studies by sibling |
|---|---:|---|
| diversity11915 | 716365409 | defect, choice, compare, confirmcuts |
| diversity12915 | 341079801 | distinct, auction, pairedcuts twice |
| diversity13915 | 185763123 | arch, archhold, archfinal twice |
| diversity14915 | 413658217 | meetverify twice, headtohead, packed |

Across 75 cases each, Reversecut scored +0.010 per 25 and Crossbid +0.040. The pairedcuts holdout alone put Reversecut below the control at −0.034. Neither estimate justifies a strong claim of improvement.

## Moving two blocks toward a meeting point

The original solver sometimes proposes a destination link and chooses two blocks to bring together. It scans the feasible interior meeting points, scoring the cost change and exposed connections. Recall samples the proposed destination from one of the archived routes half the time once the archive is full. Meeting instead uses half its attempts to compare up to five possible lengths on each side. It estimates how well each block reconnects to its old surroundings when removed. Tandem uses both mechanisms and always applies a six-length scan. The solver checks all legal constraints and retains the true best score.

| Variant | First 50 | Next 50 | Combined |
|---|---:|---:|---:|
| Recall | +0.201 | +0.023 | +0.112 |
| Tandem | +0.155 | −0.257 | −0.051 |

The rows above refer to arch and archhold for screening, then archfinal for validation. Tandem increased near-best link coverage by 3.79% but scored worse overall. Recall had 2.22% more near-best links and 1.58% fewer iterations. Neither estimate is precise enough to assume the judge will improve. The meeting comparison uses a separate validation batch on diversity14915.

[Recall](https://codeforces.com/contest/2291/submission/403117719) scored 914.010 on Codeforces. Peak time was 4734 ms and memory 60424 KB. The subsequent meetverify panel added 50 fresh cases and yielded +0.105 for Recall, bringing its 150-case average to +0.110.

Meeting gained +0.156 on the first 50 cases, then +0.176 on the separate meetverify panel. Across those 100 cases it won 52, tied 20 and lost 28 against the average of two memo1024 seeds. The mean difference scaled to 25 cases was +0.166 with a 95% bootstrap interval of +0.052 to +0.301 across profile means. This interval is exploratory because variants were screened during the work. The mean stayed positive at +0.126 after dropping the strongest profile. Meeting explored 1.82% more links among near-best samples while taking 2.96% fewer iterations. Trials were limited to about two local CPU seconds each. The headtohead panel and full wall-time packed study were collected separately after this comparison.

The extra headtohead panel gave Meeting a 0.112 lead over Crowd but a 0.204 deficit to the two-control mean. Over all 125 shorter comparisons, Meeting gained 0.092 per 25 with an exploratory profile bootstrap interval from −0.004 to +0.201. Excluding its strongest profile left +0.063. The separate 25-case full-budget packed run gave Meeting −0.207 and Recall +0.022 against memo1024. Maximum wall times were 4.809 and 4.813 seconds respectively. The data do not establish a stable score improvement.

The follow-up covers 400 distinct fresh cases and 2000 valid scored outputs. audit2.py hashes each input and checks against the preceding 1375 cases. checkcontinue.py verifies source hashes and ledger rows. Use packedstats.py for the separate release study. The per-test ledger entries retain the decimals shown by the judge. The contest displays a slightly different total, so use the displayed numbers for submission comparisons.

[Meeting](https://codeforces.com/contest/2291/submission/403118015) scored 914.005, peaking at 4734 ms and 60476 KB. It is the latest positive submission. Crowd at 914.181 remains the best single result. The target of 914.977 is 0.796 points above that best.
