static bool proposeMeeting(const State &s, RNG &rng, Move &m, int shortlist, bool soft,
                           double price) {
    int u = BADN && rng.range(4) == 0 ? BADA[rng.range(BADN)] : s.p[rng.range(N)];
    int count = min(shortlist, PREFN[u]);
    if (!count) return false;
    int v = PREF[size_t(u) * 24 + rng.range(count)];
    const int x = s.pos[u], y = s.pos[v];
    if (abs(x - y) < 3 || isAnc(u, v)) return false;
    m.type = x < y ? 2 : 3;
    m.a = min(x, y);
    m.c = max(x, y);
    const int pad = soft ? 5 : 0;
    int lower = max({m.a + 2, lo[u] + 1 - pad, lo[v] - pad});
    int upper = min({m.c - 1, hi[u] + 1 + pad, hi[v] + pad});
    for (int p : pred[u])
        if (p != v) lower = max(lower, s.pos[p] + (s.pos[p] < m.a ? 2 : 1));
    for (int q : succ[v])
        if (q != u) upper = min(upper, s.pos[q] - (s.pos[q] > m.c));
    if (lower > upper) return false;
    m.b = lower + rng.range(upper - lower + 1);
    deltaMeeting(s, m);
    Move other = m;
    other.b = lower + rng.range(upper - lower + 1);
    if (other.b != m.b) {
        deltaMeeting(s, other);
        if (deltaF(s, other, 1, price) > deltaF(s, m, 1, price)) m = other;
    }
#ifdef MEETING_LOOK_AHEAD
    // Besides the chosen join, preserve a good outgoing link of its target.
    // That link determines the split exactly.
    double best = deltaF(s, m, 1, price);
    for (int k = 0; k < min(5, PREFN[v]); ++k) {
        int split = s.pos[PREF[size_t(v) * 24 + k]];
        if (split < lower || split > upper || split == m.b) continue;
        other.b = split;
        deltaMeeting(s, other);
        double score = deltaF(s, other, 1, price);
        if (score > best) {
            m = other;
            best = score;
        }
    }
#endif
    return true;
}
