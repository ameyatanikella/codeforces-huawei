## 120. How far could optimal assignment to separated regions reach?

A candidate would give several disjoint intervals their original lengths, leave all intermediate gaps fixed, and optimally distribute contiguous jobs to the intervals using a subset DP. Before implementing it, support120.py checks its ideal reach on all 646 archived strict improvements. Every maximal sequence of consecutive old ranks in the new order has one displacement. Any movable piece must stay within such a sequence. Counting only runs with nonzero displacement gives a lower bound on the number of pieces, even if every cut were known in advance. Input to the analysis is the previous positive reference list and the paths exported by mentorprep.py. Frequency, changed interval, width, maximum displacement and the number of broken boundaries are checked before joining the rows. Weight changes by their actual improvement within the collection, counting each distinct interval once.

| Set | Changes | Gain share | Mean length | Fixed jobs | Movable runs | Covered by 10 runs | Covered by 16 |
|---|---:|---:|---:|---:|---:|---:|---:|
| All | 646 | 1 | 153.11 | 46.58 | 32.23 | .0356 | .1204 |
| Multiple separated regions | 606 | .9832 | 155.01 | 47.37 | 32.62 | .0274 | .1061 |
| Span over 50 | 563 | .9648 | 157.52 | 48.09 | 33.00 | .0208 | .0953 |

Dispersed changes are common, but reassigning ten whole pieces could only access a small share. These measurements are conditional on previously discovered changes. They do not rule out new ones. Deprioritize the restricted terminal DP. Instead estimate which *sets* of links to open during broader searches. Keep the already scheduled early walk experiments separate.
