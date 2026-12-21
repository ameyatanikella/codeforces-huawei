// Move the endpoints of [left, right] inward to form a new adjacent pair.
// The two middle blocks keep their order and shift by one in opposite directions.
static void deltaMeeting(const State &s, Move &m) {
    const int a = m.a, b = m.b, c = m.c;
    const int x = s.p[a], y = s.p[c], u = m.type == 2 ? x : y, v = u == x ? y : x;
    const int p = s.at(a - 1), q = s.at(c + 1);
    const int head = s.p[a + 1], splitLeft = s.p[b - 1];
    const int splitRight = s.p[b], tail = s.p[c - 1];
    auto arcs = [&](int a0, int a1, int b0, int b1, int c0, int c1,
                    int d0, int d1, int e0, int e1) {
        array<int, 2> sum{};
        for (uint32_t edge : {sr(a0, a1), sr(b0, b1), sr(c0, c1), sr(d0, d1), sr(e0, e1)}) {
            sum[0] += edge & 0x1FFFFu;
            sum[1] += edge >> 17;
        }
        return sum;
    };
    auto old = arcs(p, x, x, head, splitLeft, splitRight, tail, y, y, q);
    auto now = arcs(p, head, splitLeft, u, u, v, v, splitRight, tail, q);
    m.dGi = now[0] - old[0];
    m.dEi = now[1] - old[1];
    ll leftO = s.PO[b] - s.PO[a + 1], leftP = s.PP[b] - s.PP[a + 1];
    ll rightO = s.PO[c] - s.PO[b], rightP = s.PP[c] - s.PP[b];
    m.dC = leftO * PIN[x] - O[x] * leftP + O[y] * rightP - rightO * PIN[y];
    if (m.type == 3) m.dC += O[y] * PIN[x] - O[x] * PIN[y];
}

static bool precedenceMeeting(const State &s, const Move &m) {
    auto newPosition = [&](int k) {
        if (k == m.a) return m.b - (m.type == 2);
        if (k == m.c) return m.b - (m.type == 3);
        if (m.a < k && k < m.c) return k + (k < m.b ? -1 : 1);
        return k;
    };
    for (int old : {m.a, m.c}) {
        int v = s.p[old], pos = newPosition(old);
        for (int u : pred[v])
            if (newPosition(s.pos[u]) >= pos) return false;
        for (int u : succ[v])
            if (newPosition(s.pos[u]) <= pos) return false;
    }
    return true;
}

static bool feasibleMeeting(const State &s, const Move &m) {
    int x = s.p[m.a], y = s.p[m.c];
    int i = m.b - (m.type == 2), j = m.b - (m.type == 3);
    if (i < lo[x] || i > hi[x] || j < lo[y] || j > hi[y]) return false;
    for (int k = m.a + 1; k < m.b; ++k)
        if (k - 1 < lo[s.p[k]]) return false;
    for (int k = m.b; k < m.c; ++k)
        if (k + 1 > hi[s.p[k]]) return false;
    return precedenceMeeting(s, m);
}

static void applyMeeting(State &s, const Move &m) {
    rotate(s.p.begin() + m.a, s.p.begin() + m.a + 1, s.p.begin() + m.b);
    rotate(s.p.begin() + m.b, s.p.begin() + m.c, s.p.begin() + m.c + 1);
    if (m.type == 3) swap(s.p[m.b - 1], s.p[m.b]);
    s.rebuild(m.a, m.c);
}
