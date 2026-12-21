# Routing v26b and the gap to 914

**v26b is the candidate I would test next.** Keep v25 as the official benchmark. Its best reported score of 911.2607294460 leaves a gap of 2.7392705540 to 914. No v26 or v26b submission was sent. v26b gained 0.3516 per 25 in a fresh 70-input comparison and 0.0392 on the default-time set. The default-time difference is well within the uncertainty. These findings do not establish an official score of 914.

**Where the next gains need to come from.** Across 25 saved v25 routes, every legal single rotation and separated block exchange failed to improve the score. Even the best linked pair of legal rotations per route added only 0.010857 in total. This points to changing which routes the search reaches before it settles. The proposed change ranks an intermediate route by the value of the weak link that the next move can replace. It carries the true deficit through up to nine rotations. Only the final, uncredited score can earn an improvement.

On one saved 497-agent route, the most valuable legal pair began by losing 0.051772 points. It improved both collaboration and cost but added 0.826 risk. The second rotation recovered most of that risk and left a net gain of 0.007538. A rule that accepts only individually profitable moves would miss this sequence.

| Local example | Points | Token cost | Collaboration | Risk |
|---|---:|---:|---:|---:|
| Saved route | 36.350439 | 918,718,653 | 37,027.095 | 43.700 |
| First rotation | 36.298666 | 918,514,280 | 37,030.940 | 44.526 |
| Second rotation | 36.357977 | 918,421,834 | 37,035.275 | 43.782 |

The diagnostic used zero-based half-open cuts (71, 72, 212) followed by (191, 212, 213) on the intermediate order. The witness.py script reconstructs all three orders and checks their scores. The example demonstrates the search barrier. The witness is independent of the timed solver runs.
