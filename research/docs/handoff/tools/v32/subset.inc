// Exact-cost subset repair: permute k separated equal-length fragments among their slots,
// keeping up to `cap` nondominated (cost, gain, risk) labels per subset mask.
static bool subsetSlots(State &s, const vector<int> &slots, int len, int cap, double deadline) {
    int k = slots.size(), sz = 1 << k;
    if (k < 2 || k > 14) return false;
    vector<int> owner(N, -1), req(k), allow(k);
    vector<ll> tok(k), price(k), inside(k), gapPrice(k), gapInside(k), fixedPrefix(k);
    vector<double> dg(k * k), de(k * k);
    for (int i = 0; i < k; ++i) for (int t = 0; t < len; ++t) owner[s.p[slots[i] + t]] = i;
    for (int i = 0; i < k; ++i) {
        int low = 0, high = N - len; ll ctx = 0;
        for (int t = 0; t < len; ++t) {
            int v = s.p[slots[i] + t];
            low = max(low, lo[v] - t); high = min(high, hi[v] - t);
            inside[i] += ctx * PIN[v] + POUT[v] * O[v]; ctx += O[v]; price[i] += PIN[v];
            for (int u : pred[v]) {
                int q = owner[u];
                if (q < 0) low = max(low, s.pos[u] + 1 - t);
                else if (q != i) req[i] |= 1 << q;
            }
            for (int u : succ[v]) if (owner[u] < 0) high = min(high, s.pos[u] - 1 - t);
        }
        tok[i] = ctx;
        for (int j = 0; j < k; ++j) if (slots[j] >= low && slots[j] <= high) allow[j] |= 1 << i;
    }
    ll prefixCost = 0, ctx = L0;
    for (int t = 0; t < slots[0]; ++t) { int v = s.p[t]; prefixCost += ctx * PIN[v] + POUT[v] * O[v]; ctx += O[v]; }
    ll prefixTok = ctx;
    for (int j = 0; j < k; ++j) {
        int end = j + 1 < k ? slots[j + 1] : N; ll t2 = 0;
        for (int t = slots[j] + len; t < end; ++t) { int v = s.p[t]; gapInside[j] += t2 * PIN[v] + POUT[v] * O[v]; t2 += O[v]; gapPrice[j] += PIN[v]; }
        if (j + 1 < k) fixedPrefix[j + 1] = fixedPrefix[j] + t2;
        int before = s.at(slots[j] - 1), after = s.at(slots[j] + len);
        double oldG = sv(before, s.p[slots[j]]) + sv(s.p[slots[j] + len - 1], after);
        double oldE = rv(before, s.p[slots[j]]) + rv(s.p[slots[j] + len - 1], after);
        for (int i = 0; i < k; ++i) {
            dg[j * k + i] = sv(before, s.p[slots[i]]) + sv(s.p[slots[i] + len - 1], after) - oldG;
            de[j * k + i] = rv(before, s.p[slots[i]]) + rv(s.p[slots[i] + len - 1], after) - oldE;
        }
    }
    vector<ll> sumTok(sz);
    for (int m = 1; m < sz; ++m) sumTok[m] = sumTok[m & (m - 1)] + tok[__builtin_ctz((unsigned)m)];
    struct Lab { ll c; double g, e; uint64_t path; };
    vector<vector<Lab>> dp(sz);
    dp[0].push_back({prefixCost, 0, 0, 0});
    const double slope = 1.0 / max(1.0, Qsum + s.G);
    auto rank = [&](const Lab &a) { return a.g * slope - a.c * INV_B - .002 * a.e; };
    auto dom = [](const Lab &a, const Lab &b) { return a.c <= b.c && a.g >= b.g - 1e-10 && a.e <= b.e + 1e-10; };
    for (int m = 0; m < sz - 1; ++m) {
        if ((m & 63) == 0 && elapsed() > deadline) return false;
        if (dp[m].empty()) continue;
        int j = __builtin_popcount((unsigned)m);
        ll c0 = prefixTok + fixedPrefix[j] + sumTok[m];
        for (int avail = allow[j] & ~m; avail; avail &= avail - 1) {
            int i = __builtin_ctz((unsigned)avail);
            if (req[i] & ~m) continue;
            ll add = c0 * price[i] + inside[i] + (c0 + tok[i]) * gapPrice[j] + gapInside[j];
            auto &dest = dp[m | (1 << i)];
            for (const auto &a : dp[m]) {
                Lab b{a.c + add, a.g + dg[j * k + i], a.e + de[j * k + i], a.path | (uint64_t(i) << (4 * j))};
                if (b.c > B) continue;
                bool dominated = false;
                for (const auto &x : dest) if (dom(x, b)) { dominated = true; break; }
                if (dominated) continue;
                dest.erase(remove_if(dest.begin(), dest.end(), [&](const Lab &x) { return dom(b, x); }), dest.end());
                dest.push_back(b);
                if (cap > 0 && int(dest.size()) > cap) {
                    int cheap = min_element(dest.begin(), dest.end(), [](const Lab &x, const Lab &y) { return x.c < y.c; }) - dest.begin();
                    int worst = -1;
                    for (int z = 0; z < int(dest.size()); ++z)
                        if (z != cheap && (worst < 0 || rank(dest[z]) < rank(dest[worst]))) worst = z;
                    dest.erase(dest.begin() + worst);
                }
            }
        }
    }
    ++SUBC;
    double f = s.F(); const Lab *best = nullptr;
    for (const auto &a : dp.back()) {
        double val = logq(s.G + a.g) - a.c * INV_B - .002 * (s.E + a.e);
        if (val > f + 1e-12) { f = val; best = &a; }
    }
    if (!best) return false;
    vector<int> order = s.p;
    for (int j = 0; j < k; ++j) { int i = (best->path >> (4 * j)) & 15; copy_n(s.p.begin() + slots[i], len, order.begin() + slots[j]); }
    ++SUBW;
    considerRoute(s, order); // exact rescoring and validity check
    return true;
}
// Related-group selection: grow a set of single agents whose directed insertion at a chosen slot looks good.
static void subsetRepair(State &s, RNG &rng, int k, double deadline) {
    vector<int> slots; vector<char> used(N, 0);
    double slope = 1.0 / max(1.0, Qsum + s.G);
    auto add = [&](int x) { slots.push_back(x); for (int h = max(0, x - 1); h <= min(N - 1, x + 1); ++h) used[h] = 1; };
    auto val = [&](int v, int a, int b, int j) {
        return slope * (sv(a, v) + sv(v, b)) - .002 * (rv(a, v) + rv(v, b)) - double(s.PO[j] * PIN[v] + (s.PP[N] - s.PP[j + 1]) * O[v]) * INV_B;
    };
    add(rng.range(N));
    for (int t = 0; t < 4 * k && int(slots.size()) < k; ++t) {
        int j = slots[rng.range(slots.size())];
        vector<pair<double, int>> cand;
        int before = s.at(j - 1), after = s.at(j + 1);
        for (int a = 0; a < N; ++a) if (!used[a]) {
            int v = s.p[a];
            if (j < lo[v] || j > hi[v]) continue;
            cand.push_back({val(v, before, after, j) - val(v, s.at(a - 1), s.at(a + 1), a), a});
        }
        if (cand.empty()) { int a = rng.range(N); if (!used[a]) add(a); continue; }
        int top = min(6, int(cand.size()));
        partial_sort(cand.begin(), cand.begin() + top, cand.end(), greater<pair<double, int>>());
        add(cand[rng.range(1 + rng.range(top))].second);
    }
    sort(slots.begin(), slots.end());
    subsetSlots(s, slots, 1, 6, deadline);
}
