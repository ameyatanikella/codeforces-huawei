
### Contribution by score factor

I decomposed each paired score difference by multiplying each change in log quality, cost and risk by the logarithmic mean of the two scores. Summing the three columns reproduces the measured difference up to rounding. Intervals resample pairs of runs, clustering the four modeled siblings of each scenario. They do not capture generator mismatch or a change of compiler.

| v26 minus v25 per 25 | Quality | Token cost | Risk | Approx. 95% interval on total |
|---|---:|---:|---:|---:|
| Modeled | −0.115 | −0.063 | +0.258 | −0.312 to +0.375 |
| Unplanted | −0.686 | +0.232 | +1.139 | +0.253 to +1.132 |
| Controlled | +0.499 | −0.027 | −0.065 | −0.026 to +0.822 |
| Default time | −0.115 | −0.020 | −0.104 | −0.860 to +0.289 |

The most repeatable advantage in these runs is lower risk on the unplanted cases. Charging less for risk to chase higher collaboration would work against the largest observed gain in that group.

## First default-time verification for v26

All three builds ran with no time or seed override on each of 25 previously used synthetic inputs. The first attempt was interrupted before any result was recorded. I restarted the entire default-time comparison and rescored all 75 outputs, verifying their hashes, costs, gains, risks and point totals. I used six workers for this comparison and eight for the two-second comparison. Each executable used a single thread.

| Build | Local points | Valid under 5 s | Mean wall s | Max wall s | Peak MiB |
|---|---:|---:|---:|---:|---:|
| v20 | 911.3188868894 | 25 / 25 | 4.7614 | 4.7907 | 15.09 |
| v25 | 912.6928693433 | 25 / 25 | 4.7137 | 4.7379 | 25.80 |
| v26 | 912.4530166674 | 25 / 25 | 4.7142 | 4.7355 | 25.84 |

v26 won eight cases against v25, lost ten and tied seven. Its deficit was 0.239853. Even choosing between these two orders separately on each input with perfect hindsight would give only 912.997888 on this local set. That comparison does not predict a judge total.

An extra 500-agent cost case used 24.219 MiB and took 4.698 seconds. The v26 order cost 1,277,961,808,174 against a budget of 1,297,106,054,108. A separate system timing run returned another valid order and reported 4.69 seconds. The operating system denied the clock-rate query from the time utility. Peak memory comes from per-process resource reports.
