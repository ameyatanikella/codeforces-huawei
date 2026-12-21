## Selecting v26b

The first implementation, v26, added a way to repair temporarily reversed precedence edges. An experiment on 25 pairs of mirrored inputs found that disabling this feature gained 0.426 points per 25 over v26 on average. I then held the choice fixed for a second check on 70 new inputs. v26b retains the lookahead, the alternating proposal directions and the repeated-state check. It disables entry into the new precedence repair routine. The previous solver's existing precedence-preserving moves remain available.

Each 1.9-second run used the same inputs for v20, v25, v26 and the build with repair disabled. All 280 outputs were valid. The standard errors below group the two modeled siblings of each profile and use the independent unplanted inputs as separate units.

| Follow-up inputs | Cases | v26b vs v20 | v26b vs v25 | v26b vs v26 | Standard error vs v25 | Wins / losses / ties vs v25 |
|---|---:|---:|---:|---:|---:|---:|
| Modeled | 50 | +1.4872 | +0.2756 | +0.1346 | 0.1181 | 24 / 14 / 12 |
| Unplanted | 20 | +3.0374 | +0.5415 | +0.5464 | 0.3769 | 13 / 7 / 0 |
| Combined | 70 | +1.9301 | +0.3516 | +0.2523 | 0.1361 | 37 / 21 / 12 |

These results describe a separate set of inputs from the first 170 cases. I completed the summary from the saved, validated CSV after the shell wrapper stopped between the benchmark and summary. Every input had one output from all four arms. I used the label noRepair for the component experiment and packaged that configuration as v26b. The release and experimental binaries had the same normalized assembly on Apple clang 21. The code is 64,790 bytes, or 64,944 with CRLF. Its SHA-256 is `032bf71cf209035d7dd3119c869e04049f81d3865bcd726ba28006ace684cf18`. The C++20 build, mock Windows branch, sanitizer smoke comparison and 80 small optimum checks all passed.
