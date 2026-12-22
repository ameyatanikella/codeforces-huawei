# Routing v35b vs v27b

**Retain v27b as the competition reference.** Its recorded total of 911.7276417861 leaves 2.2723582139 to 914. The gap is 0.0908943 per case, or 0.15149 if 15 cases improve. Taking the highest recorded result per case through v27b gives only 912.4866628523. The new searches did not demonstrate the required gain. Neither was submitted.

## Results

Each difference compares programs in the same timing batch. Positive values favor the candidate. Sets other than the standard 25 are scaled to 25 cases. Each modeled panel used four new seeds at each of 25 profiles. The unplanted and controlled cases were reused for the two candidates.

| Candidate and sample | Cases | Candidate | v27b | Difference | Paired 95% interval | Wins / losses / ties |
|---|---:|---:|---:|---:|---:|---:|
| v35, fresh models at 2 s | 100 | 907.9233 | 907.9242 | −0.0008 | −0.226 to +0.222 | 31 / 43 / 26 |
| v35, standard at default time | 25 | 912.2246 | 912.5308 | −0.3061 | −0.737 to +0.082 | 7 / 11 / 7 |
| v35b, fresh models at 2 s | 100 | 905.4793 | 905.6504 | −0.1711 | −0.441 to +0.097 | 33 / 41 / 26 |
| v35b, unplanted at 2 s | 20 | 956.7729 | 956.6151 | +0.1578 | −0.582 to +0.866 | 13 / 7 / 0 |
| v35b, controlled at 2 s | 20 | 931.9837 | 931.8755 | +0.1082 | −0.350 to +0.552 | 10 / 10 / 0 |
| v35b, standard at default time | 25 | 912.6897 | 912.6842 | +0.0056 | -0.335 to +0.301 | 9 / 9 / 7 |

On the fresh modeled cases v35b lost 0.542 points from collaboration, saved 0.210 in token cost and 0.161 in risk. Dropping one profile at a time left changes from −0.250 to −0.114. The five largest modeled profiles contributed −0.069 to the total change per 25, with −0.102 from the others. v35b gained 1.282 per 25 against v20. The comparison with v27b determines the recommendation. The score components use the logarithmic mean of the two point values. Intervals resample 25 whole profile groups for modeled tests and individual inputs otherwise, with 10,000 bootstrap samples. They omit the uncertainty in the judge model.

The initial v35b timing run at 4.75 seconds with eight workers had two wall-time failures. v35b took 5.012 seconds on one case and v27b took 5.039 on another. Both returned legal orders. Both timeouts were charged zero in standard_b.csv, producing 865.9250 and 875.5960. The v35b time utility check on a 497-agent instance measured 4.75 seconds and 27.17 MiB.

**Final timing.** I reduced the default search budget to 4.60 seconds, which also lowers the inherited wall guard to about 4.765 seconds. In the four-worker rerun all 75 outputs passed. The slowest v35b run took 4.602 seconds. Its highest measured RSS was 25.89 MiB. The v20 control scored 911.5872. The old and new timing results are separate because both the time budget and the load changed. The 2-second panels used an explicit override. Normalized assembly was checked for the default string change. No run on the official machines was available.

## What changed

The starting file was the readable v27b release, verified against the archived copy. The official v27b compact source has SHA-256 66c74df49b1ba1849849edf0d4072f4781de6dc8e3dec2275925a958c9940a1d. The official comparison table is unchanged. Later versions supplied negative findings only. In particular, adding work to each repair trial, trading collaboration for local savings and selecting on one small development sample had all been unreliable.

* **Position repair by dynamic programming.** On a promising order that violates position windows, advance over an unchanged legal singleton or rotate two consecutive blocks covering at least one violation. Leave one agent untouched between repairs so their changed links are disjoint. The first block moves right by the length of the second. The second moves left by the length of the first. Require both lower and upper shifts even for agents that started outside their windows. Reject any crossing precedence arc. The DP finds the best combination in this restricted family for a fixed gain slope. It prices token changes with exact integer cross products and includes directed risk. The solver reconstructs the winner, checks every constraint and budget and recomputes the original score. A lower-ranked feasible option can be missed if the winner exceeds the budget.
* **Closing search.** v35 applied the DP during annealing and reheated four times. v35b retains v27b's main search until its soft window phase would close. It keeps the existing 30 trials and repair depth, samples the temperature and penalty reached on this instance, and uses two brief cooling cycles that start at the best feasible order. An outstanding relaxed state is eligible for projection before rollback. During these cycles the DP covers spans up to 40, rising to 80 at boundaries. The same live route, graph, repair kernel and incumbent are used throughout. The original archive and polishing steps share the remaining time.
* **Correctness limit.** The projection DP is conditional on the current order and the separator restriction. The global solver remains a heuristic. As in v27b, a difficult tight-budget case may defeat the initial feasibility search.

## A measured effect inside the search

On 25 instrumented development cases, 772 projection attempts produced 2 new feasible records. These are intermediate records and can later be overtaken. On dev0_12_N450 the previous feasible record was 27.5173160234. The supplied scorer rejected the relaxed order and gave 27.5184848751 to its repair. The three orders are saved alongside witness.log.

Agent 447 was at position 187 with an allowed interval of 190–195. The DP moved the two-agent block 447, 332 past the following eight agents, placing 447 at 195. The best recovered score rose by just 0.001169. This is evidence that the repair can work and also illustrates its small effect. The instrumented v35b entered the unchanged chain routine 12,743,319 times against 11,359,037 in the instrumented v27b, a 12.2% increase over the full run. The closing phase extends the use of that routine.

The final standard comparison split into +0.077 for collaboration, −0.585 for cost and +0.514 for risk. All of the net advantage disappears within the observed uncertainty.

## Experiments that did not carry through

| Development test | Observation and decision |
|---|---|
| Anneal fixed sections of up to 64 agents | Three settings lost 0.33 to 0.65 per 25. The hard-window variant gained only 0.123. |
| Compress contiguous groups into jobs and move them using bit masks | The best initial setting gained 0.554 and then lost 0.141 on the next 50. Discarded. |
| Suppress recurring repair requests | The most aggressive cache increased iterations by 11.8% but decreased repair entries by 30.4%. The similar paired-trial implementation lost 0.079 on 50. Discarded. |
| Widen the repair list on retries | Changing the candidate ranks gained only 0.012 on the follow-up. Discarded. |
| Global reheating and projection | The development winner gained 0.214 per 25 on 50 inputs. It tied on 100 fresh cases and lost at default time. |
| Closing search only | The development winner gained 0.848, but its own recorded late improvement was only 0.090. A weak control and timing variation could account for much of the apparent advantage. The independent results above supersede it. |

The most useful remaining question is how to generate new links without giving back the cost and risk savings. A useful discriminator is the net score gained from a frozen order under an equal number of proposals, followed by a fresh timed comparison. Raw counts of feasible repairs include improvements that the rest of the search can also find.

## Verification and reproduction

* Apple Clang 21, C++20, -O3 -march=native -Wall. All builds preceded their timing batches. The Mac reported 18 physical cores. Timed tests used at most eight workers with random arm order and matched inputs. All comparisons include v20 and v27b. The default set clears timing and seed overrides.
* The DP agreed with exhaustive search on 2,285 small relaxed orders. Of those, 1,737 admitted a repair and 548 were unreachable in the tested family. Each release matched the enumerated optimum on 80 small end-to-end cases. Negative controls covered duplicates, reversed precedence, extra tokens and overspending.
* The sanitizer harness exercised 73,121 accepted and 105,140 rejected attempts including precedence prechecks. Each release also passed 84 smoke outputs across four builds. The readable and compact C++20 builds produced matching normalized assembly. Syntax checks included C++17, C++23 and a simulated Windows branch. The actual judge compiler was unavailable.
* The compact v35b source is 64,885 bytes plus 168 line breaks, or 65,053 bytes with CRLF. SHA-256 is 490953d38d7d0a6fcf5a179415056dff23f1918a206e134e31615e93d42bd792.
* From a clean extraction of research/evidence/v35_evidence.zip, run `shasum -a 256 -c SHA256SUMS` and `bash research/experiments/v35/replay.sh`. Append `all` to regenerate and rerun the final timing panels. Paths for the original results, order files, scorer and generators are included. Time-limited results vary across runs. The reduced-time comparisons use the same explicit seed 12345 and 2-second override in both timing configurations.
