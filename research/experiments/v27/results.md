## v27 release checks

The 170 fresh cases used two seconds per solver as an approximate judge-speed experiment on this Mac. Each of 510 outputs passed the supplied scorer. Changes are scaled to 25 tests, with v26b as the baseline. The four synthetic siblings of a profile are grouped for uncertainty estimates.

| Fresh cases | Count | Change vs v26b | Change vs v20 | Wins / losses / ties vs v26b |
|---|---:|---:|---:|---:|
| Modeled profiles | 100 | −0.0095 | +1.7033 | 38 / 35 / 27 |
| Unplanted | 40 | +0.2483 | +3.0016 | 19 / 21 / 0 |
| Controlled | 30 | +0.0258 | +2.5317 | 14 / 12 / 4 |
| All | 170 | +0.0574 | +2.1550 | 71 / 68 / 31 |

The standard error for the combined comparison was 0.0960. For the closest modeled cases, the 95% bootstrap interval was −0.187 to +0.170 points per 25. The changes in the collaboration, cost and risk factors contributed −0.3156, −0.0345 and +0.3406 respectively. The three contributions sum to the score difference using logarithmic mean weights. The estimate of a general advantage remains weak.

The separate default-time check removed all timing and seed overrides. The wall times include startup. All 75 outputs were saved, hashed and rescored. All finished under five seconds.

| Build | Local points on 25 | Maximum wall seconds | Peak MiB |
|---|---:|---:|---:|
| v20 | 911.7344126078 | 4.779730 | 14.69 |
| v26b | 912.5415247576 | 4.739633 | 24.00 |
| v27 | 912.4875797799 | 4.740886 | 25.02 |

v27 won six comparisons with v26b, lost twelve and tied seven. The total change was −0.053945. The 95% bootstrap interval ran from −0.457 to +0.417. Collaboration contributed −0.9307, lower cost added 0.5319 and reduced risk added 0.3448. A separate 500-agent cost test measured 25.22 MiB via process accounting. The platform's time utility printed wall time but could not read the kernel clock rate, so memory values come from process resource usage.

The compact file has 64,836 bytes and 151 line breaks. At 64,987 bytes with CRLF it fits the 65,536-byte submission limit. The readable and compact C++20 sources produced matching normalized local assembly. Syntax checks covered C++17, C++23, the mock Windows clock and the Windows branch. The actual Windows toolchain was unavailable. The SHA-256 of the submission is `7a91d7b59e82f3a6c6c0aa72624c479d5bf6bfbc9233410211bdbaad1c8e9e8c`.

Address and undefined-behavior sanitizer checks covered the internal moves, accepted chains and rollbacks, plus a smoke suite with 60 valid outputs across three builds. The internal harness recorded 73,121 accepted attempts, 105,140 rejected attempts including precedence prechecks, 1,200 small dynamic program comparisons and 858 checks of nested rearrangements. A separate 80-instance enumeration found the optimum on every small case for all three builds. The independent score formula and supplied scorer agreed within tolerance.
