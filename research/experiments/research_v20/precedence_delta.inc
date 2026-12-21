// Count net changes in violated precedence edges. A rotation flips just the
// order of the two blocks. A swap flips the two endpoints against the middle
// and against each other. The current route can already have violations.
static int precedenceDelta(const State &s, const Move &m) {
    auto crossing = [&](int v, int loPos, int hiPos, int sign) {
        int diff = 0;
        for (int u : succ[v]) {
            int p = s.pos[u];
            diff += loPos <= p && p <= hiPos;
        }
        for (int u : pred[v]) {
            int p = s.pos[u];
            diff -= loPos <= p && p <= hiPos;
        }
        return sign * diff;
    };
    if (m.type)
        return crossing(s.p[m.a], m.a + 1, m.c, 1) +
               crossing(s.p[m.c], m.a + 1, m.c - 1, -1);
    int diff = 0;
    if (m.b - m.a <= m.c - m.b + 1) {
        for (int k = m.a; k < m.b; ++k)
            diff += crossing(s.p[k], m.b, m.c, 1);
    } else {
        for (int k = m.b; k <= m.c; ++k)
            diff += crossing(s.p[k], m.a, m.b - 1, -1);
    }
    return diff;
}
