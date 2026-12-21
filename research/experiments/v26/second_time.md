### Second default-time comparison

All four solvers ran on the same 25 local default-time inputs. The first comparison is reported separately below. Use the controls from this run for comparisons with v26b.

| Build | Raw local points | Valid | Under 5 s | Max wall s | Peak MiB |
|---|---:|---:|---:|---:|---:|
| v20 | 911.8558270700 | 25 | 25 | 4.8473 | 17.20 |
| v25 | 912.8282130165 | 25 | 25 | 4.8056 | 26.11 |
| v26 | 912.5552243396 | 25 | 25 | 4.8094 | 26.30 |
| v26b | 912.8673747069 | 25 | 25 | 4.8154 | 25.78 |

Against v25 the v26b result was +0.0392 points with 9 wins, 9 losses and 7 ties. The paired standard error was 0.1287.
Against v26 the v26b result was +0.3122 points with 13 wins, 6 losses and 6 ties. The paired standard error was 0.2506.

The paired 95% bootstrap interval for v26b minus v25 was −0.2143 to +0.2867 points. Lower token cost added 0.1525 points, while quality and risk lost 0.0355 and 0.0779 respectively. The slowest v26b run left 185 ms of local wall-time margin. Judge timing can differ.
