## 122. Full-time repeat and timing margin

One attempt out of 150 in shh36d failed. On shh_04_N335 v36d had used 4.6571 CPU seconds when the local release harness stopped it after 5.0056 wall seconds. This run remains in the main table with zero points. The 24 mutually valid pairs gave a conditional +.4478 per 25 versus v27b and −.1593 versus v36c. All 50 official user-reported v36d cases completed.

Use a separate serial repeat with default clocks for v20, v27b, v36c, v36d and an otherwise identical v36d with its wall guard reduced from 4.92 to 4.80. Keep the 4.75 CPU allowance. Use all 25 release cases and randomize with shuffle 631425. The change preserves the CPU allocation until the ratio of process to wall time falls below 4.75/4.80. At lower shares its maximum direct reduction in wall budget is 2.44%. It cannot prevent every possible timeout if a system pauses a process. Follow up in the simulator under reduced CPU share before publication.
