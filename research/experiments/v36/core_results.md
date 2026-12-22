## Follow-up from the two v36c submissions

Official results and judge uncertainty are in ../../results/analyses/v36c_analysis.md. The historical model selected for early tests was fixed before the two user-provided v36c runs. For the old interventions, heterogeneity.py repeats the analysis using the average across both compilers, treating an input as one observation. Across 25 inputs the correlation of v36c minus v27b with the log-ratio between v4 and v20 is −.556. Omitting one profile at a time it ranges from −.680 to −.403. Its rank correlation is −.339. The corresponding correlations for v36 and v36b were −.713 and −.723. This interaction is descriptive. It suggests the most difficult cases have continued to resist changes. The weak relationship to input size (−.183) is insufficient reason to branch on size alone. The two unlabeled reports remain provisionally assigned to v36b.

### Compact versions on the first physical suite

All 900 attempts in core01 finished with valid scores, retaining the same case and simulated CPU share across builds within each comparison. The 100 cases give four samples of each of 25 families. The source for blue2 is the frozen v36c test release.

| Compact variant | vs v27b | vs v36c | Gain vs v36c | Cost | Risk | 95% family resampling interval for the second change |
|---|---:|---:|---:|---:|---:|---:|
| v36c | +.738 | 0 | 0 | 0 | 0 | — |
| statwalk | +.688 | −.050 | +.117 | +.048 | −.215 | −.267 to +.148 |
| statcontact | +.772 | +.034 | −.207 | +.410 | −.169 | −.165 to +.194 |
| aimslotb | +.490 | −.248 | −.515 | +.478 | −.211 | −.535 to −.039 |
| steersmall | +.504 | −.233 | −.212 | +.152 | −.173 | −.487 to −.026 |

The paired estimate for v36c against v27b is +.738 [.428, 1.070], with 69 wins, 15 losses and 16 ties. Excluding any single profile left an estimated gain of at least .646 per 25. On this suite +.678 from quality and +.473 from risk outweighed −.413 from token cost. The sign of the latter differed on the full-time shh comparison. The amount in the table charges the entire score difference to the relevant changes in log utility, using the same multiplier for all components of a given case. See cfstat/core01_vs_v27b.csv, cfstat/core01_vs_blue2.csv and frontierc.log.

The seven advance contrasts in cfstat/core01_factors.csv include one that survives shared sign flips at .05. Relative to statwalk, directing a proposed link **and** moving a run of similar historical displacement reduced the score by .184 (adjusted p=.0246). Neither that policy nor the directional policy alone merits an end-to-end confirmation. Changing the contact prior left a small and uncertain advantage. Keep v36c as the release control.

The 25-case equivalent of the raw physical score was 907.679, against an official average of 912.430. The paired improvement was within .036 of the official average gain over v27b but correlation across families of the modeled and observed changes was −.225. The error in predicting case-level changes was .05248 points per case, slightly worse than using zero for all changes. The corresponding validation for v36c versus v36b understates the gain by .555. These figures are shown in ../../results/cf_local/first_physical.csv. Use fresh inputs for head-to-head testing, avoid adding a calibration offset, and report absolute levels and delta errors separately.
