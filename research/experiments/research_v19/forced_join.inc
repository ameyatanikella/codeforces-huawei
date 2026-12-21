// Repair a blocked join as one placement decision. The two endpoints are an
// indivisible unit. Other extracted agents and the unchanged backbone are
// interleaved by DP, with the original windows and precedences enforced.
static vector<int> forcedJoinOrder(const State &s, const vector<int> &removed, double stop) {
    constexpr int maxUnits = 5;
    const int units = int(removed.size()) - 1;
    const int masks = 1 << units;
    const int stride = masks * (units + 1);
    int group[505], offset[505];
    fill_n(group, N, -1);
    vector<int> backbone;
    ll prefix[506] = {L0};
    int first[maxUnits], last[maxUnits], length[maxUnits], lower[maxUnits], upper[maxUnits];
    int need[maxUnits] = {}, before[maxUnits] = {}, after[maxUnits];
    ll tokens[maxUnits] = {}, prices[maxUnits] = {}, inside[maxUnits] = {};
    for (int i = 0; i < units; ++i) {
        length[i] = i ? 1 : 2;
        first[i] = removed[i ? i + 1 : 0];
        last[i] = removed[i + 1];
        group[first[i]] = group[last[i]] = i;
        lower[i] = 0;
        upper[i] = N - length[i];
    }
    for (int v : s.p) {
        if (group[v] >= 0) continue;
        int rank = int(backbone.size());
        offset[v] = rank;
        backbone.push_back(v);
        prefix[rank + 1] = prefix[rank] + O[v];
    }
    const int fixed = int(backbone.size());
    const double slope = 1.0 / max(1.0, Qsum + s.G);
    auto edge = [&](int a, int b) { return slope * sv(a, b) - 0.002 * rv(a, b); };
    for (int i = 0; i < units; ++i) {
        after[i] = fixed;
        for (int j = 0; j < length[i]; ++j) {
            int v = j ? last[i] : first[i];
            lower[i] = max(lower[i], lo[v] - j);
            upper[i] = min(upper[i], hi[v] - j);
            inside[i] += tokens[i] * PIN[v];
            tokens[i] += O[v];
            prices[i] += PIN[v];
            for (int p : pred[v]) {
                if (group[p] < 0) before[i] = max(before[i], offset[p] + 1);
                else if (group[p] != i) need[i] |= 1 << group[p];
                else if (!j) return {};
            }
            for (int q : succ[v])
                if (group[q] < 0) after[i] = min(after[i], offset[q]);
        }
        if (lower[i] > upper[i] || before[i] > after[i]) return {};
    }
    int count[1 << maxUnits] = {};
    ll extra[1 << maxUnits] = {};
    for (int mask = 1; mask < masks; ++mask) {
        int bit = __builtin_ctz(unsigned(mask)), rest = mask & (mask - 1);
        count[mask] = count[rest] + length[bit];
        extra[mask] = extra[rest] + tokens[bit];
    }

    const double unreachable = -1e100;
    vector<double> dp(stride, unreachable), next(stride);
    vector<uint8_t> parent(size_t(fixed + 1) * stride, 255);
    dp[units] = 0.0;
    const double insideEdge = edge(first[0], last[0]);
    for (int i = 0; i <= fixed; ++i) {
        if ((i & 15) == 0 && elapsed() >= stop) return {};
        fill(next.begin(), next.end(), unreachable);
        const int prevBackbone = i ? backbone[i - 1] : -1;
        for (int mask = 0; mask < masks; ++mask) {
            const int base = mask * (units + 1), position = i + count[mask];
            const ll context = prefix[i] + extra[mask];
            for (int prev = 0; prev <= units; ++prev) {
                double value = dp[base + prev];
                if (value == unreachable) continue;
                int u = prev == units ? prevBackbone : last[prev];
                if (i < fixed) {
                    int v = backbone[i];
                    if (lo[v] <= position && position <= hi[v]) {
                        int dest = base + units;
                        double cand = value + edge(u, v) - (context * PIN[v]) * INV_B;
                        if (cand > next[dest]) {
                            next[dest] = cand;
                            parent[size_t(i + 1) * stride + dest] = prev;
                        }
                    }
                }
                for (int j = 0; j < units; ++j) {
                    if ((mask & (1 << j)) || (need[j] & ~mask) || i < before[j] ||
                        i > after[j] || position < lower[j] || position > upper[j]) continue;
                    int dest = (mask | (1 << j)) * (units + 1) + j;
                    double cand = value + edge(u, first[j]) + (j ? 0.0 : insideEdge) -
                                  (context * prices[j] + inside[j]) * INV_B;
                    if (cand > dp[dest]) {
                        dp[dest] = cand;
                        parent[size_t(i) * stride + dest] = prev;
                    }
                }
            }
        }
        if (i < fixed) dp.swap(next);
    }
    const int base = (masks - 1) * (units + 1);
    int prev = int(max_element(dp.begin() + base, dp.end()) - (dp.begin() + base));
    if (dp[base + prev] == unreachable) return {};
    vector<int> order(N);
    int i = fixed, mask = masks - 1;
    for (int k = N; k > 0;) {
        int previous = parent[size_t(i) * stride + mask * (units + 1) + prev];
        if (prev == units) order[--k] = backbone[--i];
        else {
            order[--k] = last[prev];
            if (prev == 0) order[--k] = first[prev];
            mask ^= 1 << prev;
        }
        prev = previous;
    }
    return order;
}

struct JoinRepairStats {
    int solved = 0, available = 0, accepted = 0, improved = 0;
};

static void forcedJoinPass(State &s, RNG &rng, double stop, JoinRepairStats &stats,
                           double invTemperature = 0.0) {
    if (N < 30 || elapsed() >= stop) return;
    Move best;
    int from = -1, to = -1;
    double priority = 0.0;
    for (int sample = 0; sample < 56; ++sample) {
        int x = rng.range(N), u = s.p[x];
        if (!PREFN[u]) continue;
        int v = PREF[size_t(u) * 24 + rng.range(min(10, PREFN[u]))], y = s.pos[v];
        if (x == y || x + 1 == y || isAnc(u, v) ||
            max(lo[u], lo[v] - 1) > min(hi[u], hi[v] - 1)) continue;
        bool intervening = any_of(succ[u].begin(), succ[u].end(),
                                  [&](int w) { return w != v && isAnc(v, w); });
        if (intervening) continue;
        Move m;
        bool moveTarget = rng.range(2);
        if (x < y) {
            m.a = moveTarget ? x + 1 : x;
            m.b = moveTarget ? y : x + 1;
            m.c = moveTarget ? y : y - 1;
        } else {
            m.a = y;
            m.b = moveTarget ? y + 1 : x;
            m.c = x;
        }
        deltaBlock(s, m);
        double value = deltaF(s, m, 1);
        if (invTemperature > 0.0) {
            double lost = sv(u, s.at(x + 1)) + sv(s.at(y - 1), v);
            value = max(value, 0.6 * (sv(u, v) - 0.5 * lost) * s.invQG);
        }
        double weight = value * (0.75 + rng.uni() * 0.5);
        if (weight > priority && (invTemperature > 0.0 || !feasibleBlock(s, m))) {
            priority = weight;
            from = u;
            to = v;
            best = m;
        }
    }
    if (from < 0) return;
    vector<int> removed{from, to};
    if (invTemperature > 0.0) {
        for (int v : {s.at(s.pos[from] + 1), s.at(s.pos[to] - 1)})
            if (v >= 0 && find(removed.begin(), removed.end(), v) == removed.end())
                removed.push_back(v);
    }
    vector<int> blockers;
    const int shiftLeft = best.b - best.a, shiftRight = best.c - best.b + 1;
    for (int k = best.a; k <= best.c; ++k) {
        int v = s.p[k];
        if (v == from || v == to) continue;
        int pos = k + (k < best.b ? shiftRight : -shiftLeft);
        if (pos < lo[v] || pos > hi[v]) blockers.push_back(v);
    }
    for (int endpoint : {from, to}) {
        const auto &adjacent = endpoint == from ? succ[from] : pred[to];
        for (int v : adjacent)
            if (v != from && v != to && best.a <= s.pos[v] && s.pos[v] <= best.c)
                blockers.push_back(v);
    }
    while (!blockers.empty() && removed.size() < 6) {
        int pick = rng.range(int(blockers.size())), v = blockers[pick];
        blockers[pick] = blockers.back();
        blockers.pop_back();
        if (find(removed.begin(), removed.end(), v) == removed.end()) removed.push_back(v);
    }
    for (int tries = 0; tries < 24 && removed.size() < 4; ++tries) {
        int v = s.p[best.a + rng.range(best.c - best.a + 1)];
        if (best.c - best.a + 1 <= int(removed.size())) break;
        if (find(removed.begin(), removed.end(), v) == removed.end()) removed.push_back(v);
    }
    ++stats.solved;
    auto order = forcedJoinOrder(s, removed, stop);
    if (order.empty()) return;
    ++stats.available;
    State candidate;
    candidate.init(order);
    if (candidate.cost > B) return;
    const double change = candidate.F() - s.F();
    if (change <= 1e-12 &&
        (invTemperature == 0.0 || rng.uni() >= fastAccept(change * invTemperature))) return;
    if (!validOrder(order)) return;
    s = std::move(candidate);
    offerBest(s);
    ++stats.accepted;
    stats.improved += change > 1e-12;
}
