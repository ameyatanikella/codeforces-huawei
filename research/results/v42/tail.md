# v42b search and replay

[Compact v42b](../../../versions/v42b.cpp) · [Readable v42b](../../sources/unreleased/solver_v42b.cpp) · [Diff against original v38](../../experiments/v42/tail.diff) · [Build and benchmark commands](../../experiments/v42/README.md)

v42b starts again from original v38. It retains the annealing and original merge schedules. It reuses the beam after both original polishing calls if there are at least 50 agents, a legal answer and more than 0.5 ms left. The internal time limit stays at 4.75 s by default. The added call uses the remaining time up to that same limit.

The beam explores reorderings of route pieces. It normally discards a partial route when other prefixes rank higher. Late in a scan, there may be no surviving route whose early pieces remain in place. The new pass gives top priority to a prefix using the same set of pieces as the current best route and ending in the same piece. This allows a deviation to start later. An equivalent prefix with a higher approximate reward can replace it. Hashing and beam limits can still lose alternatives. The extra pass uses width 72 and tries up to nine preferred links per piece.

```cpp
if (guard) {
    if (i == k && tail.a == suffix.a && tail.b == suffix.b) fit = low + 2.;
    else fit = min(fit, low + 1.34);
}
```

This only changes the ranking. A reconstructed route must pass the full order, precedence, window and budget tests and beat the current score with the true nonlinear formula. The incumbent from the same run survives if the extra pass finds nothing better. Separate wall-clock runs can return different incumbents before this point. The beam checks the deadline between batches, so a batch can finish slightly past the internal time limit.

## Development on saved orders

The [comparison](replay.log) starts from the same saved 100 original v38 routes and 100 v36d routes per method. The scorer checked all 1,200 resulting orders. Each method received up to 18 ms of extra search per order. The diagnostic reconstructs search data from the provided order. It cannot reproduce the evolving history of the full solver. These inputs were used to select the method.

| Method | Wins over v38 | Change per 25 | Wins over v36d | Change per 25 |
|---|---:|---:|---:|---:|
| Exchange two separated blocks | 0 | 0 | 0 | 0 |
| Try a rotation and repair its weakest new link | 1 | +0.00105 | 1 | +0.00057 |
| Split time between both moves | 1 | +0.00105 | 1 | +0.00057 |
| Overlapping windows, width 48 | 6 | +0.00687 | 2 | +0.00086 |
| Overlapping windows, width 96 | 1 | +0.00105 | 2 | +0.00081 |
| Select scattered pieces, width 72 | 4 | +0.00762 | 3 | +0.00148 |

The last row had the largest point gain against both controls. It motivated v42b, with an additional cap on the other bins to prioritize the reference label. The measured gain was tiny relative to the 2.126 points needed on Codeforces. [Block and repair trials](finish_scan.csv) · [Beam trials](band_scan.csv)

## Reproducing the comparison

The label `tail` in the raw files denotes the [frozen compact source](tail_hashes.log). The label `tailtrace` denotes a separate readable build with [diagnostic output](../../experiments/v42/trace.py). It stores the order immediately before the extra search and writes it to stderr after the timed search. The original scorer checks the stored order and the final order separately. This comparison isolates the contribution of the extra search within that run. The synchronized comparison applies to the diagnostic build only.

[Fixed-clock replay](tail_fixed.log) verified expanded token equivalence and matching orders and scores for the compact and readable builds on both public examples and 25 additional inputs. The [sanitizer run](tail_sanitizer.log) checked the shared solver, including 175 trellis comparisons, 252 small beam comparisons, 80,169 move deltas and 7,915 repair chains.
