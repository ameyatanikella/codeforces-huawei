## Research trail and rejected ideas

The development logs include repeated inputs, several variants per input and parameter selection on the same results. They are useful for debugging mechanisms and cannot stand in for the fresh comparison. The archive includes the reading notes from the previous iteration, with page references for the 12 supplied PDFs, and the earlier calibration data.

| Source | Test or design decision |
|---|---|
| [Gambardella and Dorigo, INFORMS Journal on Computing](https://iridia.ulb.ac.be/~mdorigo/Published_papers/All_Dorigo_papers/GamDor2000informs.pdf) | Studied precedence-preserving exchanges in the sequential ordering problem. Tested precomputed three-cut choices and crossing-arc checks. The submitted kernel checks the arcs that can cross in the wrong direction. |
| [Balas and Simonetti, INFORMS Journal on Computing](https://doi.org/10.1287/ijoc.13.1.56.9748) | Restricted order neighborhoods can be optimized by dynamic programming. The donor interval neighborhood here is a separate derivation. |
| [Whitley, Hains and Howe, GECCO](https://www.cs.colostate.edu/sched/pubs/gecco09tunnel.pdf) | Partition crossover suggests finding independent pieces of two parents. Directed links and token cost require explicit boundary charges. For this problem one untouched agent is a sufficient separator. |
| [Battiti and Tecchiolli, ORSA Journal on Computing](https://iaorifors.com/paper/22633) and [Voudouris, Tsang and Alsheddy, Guided Local Search](https://www.bracil.net/CSP/papers/VTA-GLS-Handbook2010.pdf) | Measured repeated visits and tried discouraging them. In the last fifth of one diagnostic, 67.7% of 274,573 accepted moves revisited a fingerprint of total gain, cost and risk within 524,288 attempts. An aggregate match need not be the same order. Banning returns or driving the search toward newly damaged links did not reliably help. |
| [Volgenant, European Journal of Operational Research](https://doi.org/10.1016/j.ejor.2004.09.015) | Evaluated an assignment relaxation and alternating-path replacement costs. The fast variant uses reduced costs only. The matching can contain multiple disconnected cycles. |
| [PARCO conflict handling](https://github.com/ai4co/parco/blob/a118c704/parco/models/agent_handlers.py), the attached asymmetric constraint paper, pages 17–20, and Graph Based Optimization, pages 6–7 | Multiple sources compete for the same destination. The implementation estimates displacement at both endpoints and periodically reverses which endpoint initiates a proposal. No learned network is involved. |
| Attached AAMAS tutorial, slides 62–67 and 86, and SALDAE, pages 4–6 | Boundary information passed between subproblems and recombination of two solutions suggested the donor filtering experiment. The ordered-pair cancellation and recurrence were derived for this task. |

The search also tested temporary precedence violations, dual relocations, adaptive heat, paired historical links, and choosing the cut by its deletion loss. None provided a consistent large gain in the screening runs. Detailed settings and raw scores appear in the numbered scripts and CSVs.

## Checks and reproduction

- The readable and compressed builds produced identical optimized machine instructions after normalization of source filenames in assembly. The submission has 64,806 bytes and 134 LF characters, or 64,940 bytes with CRLF. The preprocessor aliases are declared after system headers. Both copies of v20 and the v21 source are unchanged.
- The supplied C++ scorer and the independent objective matched on 240 outputs from 80 random instances with up to eight agents. All 240 matched exhaustive optima within tolerance. The offline upper bound covered those 80 optima too.
- The instrumented checks compared slot profiles with exhaustive subsets, donor recombination with 1,200 enumerations at constant gain, and 95,722 rotations and 103,039 separated exchanges with full route reconstruction. Invalid and valid proposals were both tested. The 40 end-to-end smoke runs, including the baseline, also passed. Sanitizers covered the internal checks and candidate smoke runs.
- On a 500-agent cost instance, the candidate used 22.516 MiB of peak resident memory and 4.751 s of elapsed time in a single-process measurement. The system denied the kernel clock-rate query used by the time utility. The memory value came from the child process resource report. The largest elapsed time across the 25 default candidate runs was 4.927 s. The nominal CPU target is 4.75 seconds with a 4.92-second wall guard. The Windows path passed syntax checks only. Local results cannot guarantee the judge's timing or memory.
- The adverse runtime check replayed 50 of the 100 main proxies. With 2.00 seconds for v20, 1.867 for v21 and 1.80 for v22, the candidate beat v20 by 0.731 points per 25 and trailed v21 by 0.417. This deliberately uneven comparison is a sensitivity check.
- The archive was extracted to a separate directory. Recompilation from that copy reproduced both sample scores, the 1,200 comparison checks, and all 240 exhaustive result checks.
- Extract the archive and run the following from its root in a fresh copy. The smoke option recompiles all three programs, scores the samples, checks the packaging and runs the small exhaustive tests. Omitting the option generates the 200 inputs and runs the full fresh comparison plus the offline bound. The option `both` includes the second comparison. Clock-driven searches can return different routes on rerun. The prior large development datasets and binaries are excluded.

```bash
bash research/experiments/v22/replay-final.sh smoke
```

The contest program reads one instance from standard input and writes only the permutation. No submission was made. Under the stated last-positive rule, v21 is still the system candidate if it is the most recent positive submission.
