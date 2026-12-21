## 14. Standard unrestricted budget

bash standard1.sh after bash delta.sh. Each candidate and controls go through the entire default path from stdin, without seed/time overrides and with four workers. 25 cases.
| Arm | Total | Delta | SE | Quality | Cost | Risk | Wins/losses/ties |
|---|---:|---:|---:|---:|---:|---:|---:|
| v20 | 911.165 | −1.245 | 0.307 | −2.009 | +0.938 | −0.173 | 3/16/6 |
| v27b | 912.410 | 0 | | | | | |
| vnext | 912.826 | +0.416 | 0.227 | +0.556 | −0.527 | +0.387 | 15/4/6 |
| vsim | 912.922 | +0.513 | 0.206 | +0.688 | −0.718 | +0.542 | 15/4/6 |
| vsky | 912.980 | +0.570 | 0.189 | +0.356 | −0.189 | +0.403 | 16/3/6 |
| vstar | 913.027 | +0.617 | 0.223 | +0.416 | −0.406 | +0.608 | 15/4/6 |
| vwave | 912.487 | +0.077 | 0.260 | +0.002 | −0.666 | +0.741 | 12/7/6 |

All valid. Hindsight best by case scores 913.4207 on the local panel. This pool alone cannot reach 914, even neglecting the cost of selection. On vstar, a loss of 0.794 in cost on the first case is larger than the total cost penalty. Link gain +0.543 and risk +0.180 there partially compensate. vsky is similar on that case, with a smaller aggregate cost penalty. Read the other known panels in ledgers.md. No use of profile IDs to choose search behavior.
