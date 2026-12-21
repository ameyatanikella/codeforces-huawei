The first panel used s1217a and nine workers. The two-second wall budget translated to less than 1.5 CPU seconds on about 40 cases per solver. The contrast100 comparison used seven workers. See [timing](load.log) and [the independent rescoring check](audit.log). The comparison uses Apple Clang with native optimization, and the contest judge uses Windows GCC. The local panels measure changes between versions. Their point totals do not predict the official score.

### Choosing between constructors

[Glide](../../versions/glide.cpp) uses the longer exploratory schedule if the mean original scheduling window contains more than 160 positions. This is a structural choice fixed on the development set, without any case IDs. It otherwise uses the shorter initial schedule with block relocations. [Policy comparison](selection-test.log) is a replay using the two measured outputs per instance. It is an estimate, not a timed run of the combined binary.

The selector replay gave +0.3365 on the development set and +0.1039 per 25 on contrast100, relative to two runs of original v38. The selector was fixed before inspecting contrast100 results. A third timing comparison uses the packed Glide solver directly on the separate finalist set.

### Build and resource checks

All builds passed 123 additional short-clock inputs and 12 AddressSanitizer and UndefinedBehaviorSanitizer tests each. Two full-budget local runs per solver used p13 and p23. These tests do not bound worst-case time on the judge.

| Packed source | CRLF bytes | Max local wall time | Max local RSS |
|---|---:|---:|---:|
| [Altitude](../../versions/altitude.cpp) | 64,977 | 4.70 s | 37.95 MiB |
| [Updraft](../../versions/updraft.cpp) | 64,993 | 4.69 s | 38.11 MiB |
| [Glide](../../versions/glide.cpp) | 64,990 | 4.75 s | 37.72 MiB |

See [build and memory checks](integrity.log), [source hashes](checksums.log), and [fixed-work equivalence](equal.log). Four Linux GCC builds per candidate passed using GCC 13.2 and 14.2 with both G++20 and G++23. Each packed source matched all 27 outputs of its readable version when the timer returned the same increasing counter. [Glide also matched the selected solver](selection.log) for those 27 cases.
