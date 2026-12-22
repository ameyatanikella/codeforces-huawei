# Relay, a standalone routing solver

[Relay](../../versions/relay.cpp) implements a new solver directly from the problem and the scorer. The [development file](../../sources/unreleased/solver_relay.cpp) is byte-identical. It contains its own input, precedence propagation, scheduler, search, archive, validation and output. It does not invoke or include either reference solver. SHA-256 is e10a415ff53a86251cf19ac16eafc9a2c88c325afbb41561cfcf4a43293aa9b2. The source has 41,282 bytes and 1,113 line feeds, or 42,395 bytes with CRLF.

## Results

**Keep [original v38 on GNU G++23](../../../versions/compact/v38_original_final.cpp).** Relay averaged 900.1165 versus 900.3882 per 25 for v38. The [paired difference](../../experiments/relay/summary.log) was −0.2717 across two runs on the same 100 inputs. The target was +1.000. No Codeforces test or submission was made for these candidates.

| Local check | Original v38 | Repeat v38 | Mean v38 | v36d | Relay | Relay minus mean (paired SE) |
|---|---:|---:|---:|---:|---:|---:|
| [100 modeled cases](../../experiments/relay/screen.log), simulated judge time, normalized to 25 | 900.4695 | 900.3711 | 900.4203 | 900.2815 | 900.1314 | −0.2889 (0.1075) |
| [Repeat on the same 100 cases](../../experiments/relay/weave100.log), simulated judge time, normalized to 25 | 900.2941 | 900.4181 | 900.3561 | 900.2433 | 900.1016 | −0.2545 (0.1039) |
| [25 separate shadow cases](../../experiments/relay/shadow.log), default local time | 913.3383 | 913.5435 | 913.4409 | 913.3991 | 913.0691 | −0.3718 (0.1808) |

All 1,000 outputs on the main panel and all 100 on the shadow panel passed the local scorer. The main panel reused modeled cases from development and a calibrated native C++23 simulation. Host CPU share fell from 0.963 to 0.744 during the first run and the harness recalibrated. The second run stayed between 0.942 and 0.944. All arms ran under matched settings within each run. The shadow panel used native C++23 with each solver's own default clock. These local totals cannot establish a Codeforces rank.

Using the mean of two Relay runs and four original v38 runs on each input, Relay won 36, lost 46 and tied 18. The paired standard error across inputs was 0.0869 per 25. These comparisons reuse siblings across 25 profiles. Grouping the second run by profile gives a larger standard error of 0.1627 for Relay.

The [saved routes from the second comparison](../../experiments/relay/limits.log) show how much a selection rule could have recovered on this panel. Taking the highest score after seeing all five full-time outputs per input would give +0.4224 per 25 over the paired v38 mean. Picking only between Relay and Weave gives −0.0425. This calculation ignores the combined runtime. It bounds selection among these particular outputs only. Relay and v38 differed on 19.6% of consecutive links on average, compared with 18.0% for two runs of v38.

In the first comparison the prefix archive earned **+0.6095 per 25** against the same solver with the archive disabled and its time returned to the walk (899.5218). It won 67 cases, lost 16 and tied 17, with paired SE 0.1205. Against the v38 mean, Relay won 33, lost 47 and tied 20. The [score decomposition](../../experiments/relay/final100.log) attributes +0.8087 to link quality, −1.1788 to token cost and +0.0812 to risk. Profiles p10 and p23 account for 0.2252 of the net deficit. On those two profiles the shortfall mostly comes from links and risk. Other profiles account for most of the higher token bill. The token component cost 1.1918 points on the repeat and 1.111 points on the shadow panel.

An adjacent-interval variant, [Ribbon](../../sources/unreleased/solver_ribbon.cpp), jointly chose rotations on two, three or four consecutive groups. On a [25-case development run](../../experiments/relay/ribbons.log) the three-group version finished closest at −0.0510 (SE 0.2082) relative to the paired v38 mean. Two groups gave −0.2596 and four gave −0.5420. This trial did not establish an advantage.

[Weave](../../sources/unreleased/solver_weave_short.cpp) partitions an interval from one route into two ordered lists. Each pair of prefix lengths determines exactly how many tokens have been generated. This makes it possible to search all interleavings in quadratic time while retaining both possible final agents. The recurrence uses linearized link gains, exact token and risk terms, soft windows, hard prerequisites and optional random noise. Each proposed rearrangement is scored again with the nonlinear objective. The short variant uses 28–56 agents and tries a merge every 512 proposals after the first 16% of the walk. It gained 0.0521 per case against a matched version without interleaving on [12 wide-window cases](../../experiments/relay/weave1.log). A [25-case pilot](../../experiments/relay/woven.log) yielded +0.1885 against the same control and −0.0908 against paired v38.

The [full Weave comparison](../../experiments/relay/second100.log) scored 899.9764, down 0.3797 per 25 against v38 and 0.1252 against Relay. Its pilot gain did not hold. The interleaving variant remains experimental.

## Earlier one-point improvements

- [v24](v24_analysis.md) improved the judge total from 909.9866 to 911.0809, a gain of 1.0943 over v23. Paying for two exchanges with one acceptance draw let the second repair a weak connection created by the first.
- [v36c](v36c_analysis.md) gained 1.0041 per 25 against v27b on its initial local check. The important idea was to keep the sets of scheduled jobs observed during a single search. A path over those sets can produce an order that the search itself never visited.

Those results used older controls. The current target is a further +1 per 25 over the mean of two original v38 controls. v36d is a secondary reference. The requested Codeforces test is conditional on that gain. No submission by the assistant.

## Design

Relay schedules agents under release dates, deadlines and the directed precedence graph. While walking through permutations it keeps exact integer token, gain and risk totals. Moving a block with token count O1 and total input price P1 after the next block with O2 and P2 changes the bill by O2 × P1 − O1 × P2. A transaction can extend at a weak new edge and roll back all provisional rotations. The full objective and original hard constraints are checked before accepting a new output. Temporary window violations are allowed only in the walk.

The archive records whole orders and, later, changed prefix fingerprints in a separate ring for each prefix length. A job leaves one of three 12-bit hash fields untouched. Matching that field finds candidate transitions. The rest of the fingerprint and the decoded agent identify possible single-job extensions. Each DP state keeps the best score for each final agent. Fingerprint collisions can change the search, so the recovered order is validated independently. The DP linearizes the logarithm at the current best route. Exact rescoring decides whether to retain it. A bounded search over up to 63 groups rearranges the remaining weak junctions and accounts for pairwise token costs.

The solver is heuristic. It can miss a feasible route on an exceptionally tight, unseen budget. If the initial constructions fail the budget, a subset program minimizes the bill up to 20 agents, then a cost-directed search handles larger cases. Inputs of 10 agents or fewer use bounded enumeration. There is no reliance on stored outputs or case IDs.

## Development experiments

The [plan](../../experiments/relay/plan.md) describes the hypotheses. Each row contrasts a candidate with a control in the same 2-second native C++23 run and with the paired v38 mean. Parentheses contain standard errors. The first four rows and weave1 are points per case on 12 wide-window cases. Other rows are totals per 25 on one sibling per profile. These are exploratory estimates on reused inputs. They should not be added together. Data and diagnostics are in bin/relay under the listed experiment names.

| Experiment | Candidate | Control | Change from control | Change from v38 |
|---|---|---|---:|---:|
| first | one | none | +0.1163 (0.0574) | -0.1911 (0.0285) |
| first | full | one | -0.0057 (0.0332) | -0.1968 (0.0261) |
| graph1 | basic | fixed | +0.0275 (0.0415) | -0.1626 (0.0196) |
| graph1 | twostep | fixed | -0.0355 (0.0610) | -0.2257 (0.0391) |
| cross | little | plain | +0.1119 (0.2594) | -0.4455 (0.2317) |
| grids | reset | steady | +0.4638 (0.3627) | -0.5982 (0.2724) |
| blocks | group | ctrl2 | +0.4674 (0.3025) | -0.4176 (0.2382) |
| money | early | plain | +0.5520 (0.6109) | -0.3515 (0.2653) |
| legal | more | plain | -0.0182 (0.2335) | -0.7767 (0.3891) |
| sampling | both | off | +0.2284 (0.1728) | -0.1361 (0.1524) |
| sparse25 | thin | base9 | +0.3400 (0.2487) | -0.3180 (0.1735) |
| ribbons | three | plain | +0.1954 (0.3657) | -0.0510 (0.2082) |
| weave1 | short | plain | +0.0521 (0.0276) | -0.0284 (0.0259) |
| woven | short | plain | +0.1885 (0.2419) | -0.0908 (0.2216) |

The initial experiments used correlated random bits for agent selection and the acceptance threshold. This made some agents systematically easier to move. Independent draws replaced them before the corrected panel. A diagnostic also caught a missing window charge on the unchanged middle of an equal-length exchange. It was fixed before timing the exchange and all later builds.

The first trial switches one repair on and then permits recursive extensions. Graph1 tests one- and two-agent prefix transitions. Cross adds an exchange across a middle block. Grids feeds prefix improvements back into the walk. Blocks introduces the final group search. Money varies token prices. Legal projects near-legal orders. Sampling combines a scan over insertion gaps with several trials for the third cut. Sparse25 adds changed-prefix records.

## Verification and reproduction

From the workspace root, scripts under [research/experiments/relay](../../experiments/relay) reproduce the checks. Run freeze.py thin to regenerate the frozen source, smoke.sh to compile and test with AddressSanitizer and UndefinedBehaviorSanitizer, and exact.py for the independent tiny-instance oracle. The smoke tests used both examples and ten modeled instances with per-move and undo validation. All twelve passed. The scorer is unchanged.

The [independent enumeration check](../../experiments/relay/tiny.log) found 80 valid and optimal outputs on 80 small inputs with 1–8 agents. The [compiler check](../../experiments/relay/gcc.log) passed GCC 13.2 and 14.2 with both C++20 and C++23. A [default run](../../experiments/relay/memory.log) on p23_s00_N497 took 4.73 seconds and reached 60.2 MiB resident memory. The maximum simulated wall time for Relay in the 100-case comparison was 4.734 seconds. These timings do not guarantee a judge runtime.

From the root, use the following commands, choosing unused run names each time. Both comparisons use the same 100 modeled inputs from s1217a, with matched simulated time, shuffled arm order and nine workers. The first run's fifth arm, noArchive, switches off saved orders, prefix rings and checkpoints, and reallocates those milliseconds to the main walk. The second run instead compares the short interleaving algorithm with Relay.

```bash
bash research/experiments/relay/screen.sh relay_retest
bash research/experiments/relay/confirm.sh weave_retest
python3 research/experiments/relay/limits.py weave_retest
```
