from pathlib import Path
s=Path('../solver_v17.cpp').read_text().replace('v17, adaptive global and per-agent window penalties','v18, history-guided chain rotations').replace('solver_v17_submit.cpp','solver_v18_submit.cpp')
s=s.replace('static LinkHistory recent;', '''static LinkHistory recent;

// Compare this route with a single earlier snapshot. Store the length of
// each shared chain in both directions, indexed by agent so the information
// still gives a useful size hint after the chain moves. Occasionally split
// an intact run to allow shorter proposals inside a stable region.
static int forwardRun[505], backwardRun[505];
static void markRuns(const State &s, RNG &rng) {
    int col = rng.range(recent.count), start = 0;
    for (int i = 0; i < N; ++i) {
        if (i + 1 == N || recent.next[s.p[i]][col] != s.p[i + 1] || !rng.range(12)) {
            for (int k = start; k <= i; ++k) {
                forwardRun[s.p[k]] = i - k + 1;
                backwardRun[s.p[k]] = k - start + 1;
            }
            start = i + 1;
        }
    }
}'''.replace('    ','\t'))
s=s.replace('int a1 = sd ?', '''// Half the time, try moving the chain starting at the new
        // successor or ending at its predecessor. Keep short random gaps
        // for overlong chains and before the first snapshot comparison.
        int run = sd ? forwardRun[s.p[y]] : backwardRun[px];
        if (shortlist && !(r2 & (1ULL << 47)) && run && run <= 18) gap = run;
        int a1 = sd ?'''.replace('    ','\t')).replace('if (shortlist) {\n\t\t\t\t// Each history','''if (shortlist) {
                if (recent.count >= 4 && !(iters & 8191)) markRuns(s, rng);
                // Each history'''.replace('    ','\t'))
Path('../solver_v18.cpp').write_text(s)
