#define main baseline_solver_main
#include "v17.cpp"
#undef main
#include "forced_join.inc"

#include <cassert>

static void checkBlockedRelocations() {
    N = 5;
    B = 1000;
    INV_B = 1.0 / B;
    Qsum = U = 5.0;
    L0 = 0;
    O.assign(N, 0);
    PIN = POUT = O;
    succ.assign(N, {});
    pred = succ;
    lo = {0, 1, 0, 0, 4};
    hi = {4, 1, 4, 4, 4};
    SR.assign(N * N, 0);
    const vector<int> known{3, 1, 0, 2, 4};
    for (int i = 1; i < N; ++i) SR[known[i - 1] * N + known[i]] = 90000;
    State state;
    state.init({0, 1, 2, 3, 4});
    assert(!validOrder({1, 0, 2, 3, 4}));
    assert(!validOrder({0, 2, 1, 3, 4}));
    auto repaired = forcedJoinOrder(state, {0, 2, 3}, 1e9);
    assert(repaired == known && scoreF(repaired) > state.F());
}

int main() {
    checkBlockedRelocations();
    RNG rng(9016849);
    int feasible = 0, impossible = 0;
    for (int trial = 0; trial < 128; ++trial) {
        N = 5 + rng.range(4);
        B = 150000;
        INV_B = 1.0 / B;
        Qsum = 30.0;
        L0 = 13;
        U = Qsum + 100.0 * (N - 1);
        O.resize(N);
        PIN.resize(N);
        POUT.resize(N);
        lo.resize(N);
        hi.resize(N);
        pred.assign(N, {});
        succ.assign(N, {});
        SR.resize(N * N);
        vector<int> reference(N);
        iota(reference.begin(), reference.end(), 0);
        for (int u = 0; u < N; ++u) {
            O[u] = rng.range(250);
            PIN[u] = rng.range(80);
            POUT[u] = rng.range(10);
            lo[u] = trial % 3 ? max(0, u - rng.range(N)) : 0;
            hi[u] = trial % 3 ? min(N - 1, u + rng.range(N)) : N - 1;
            for (int v = u + 1; v < N; ++v) {
                if (!rng.range(6)) {
                    succ[u].push_back(v);
                    pred[v].push_back(u);
                }
            }
        }
        for (auto &entry : SR) entry = rng.range(100001) | (rng.range(1001) << 17);
        propagateWindows();
        State state;
        state.init(reference);

        vector<int> pool = reference;
        for (int i = N - 1; i > 0; --i) swap(pool[i], pool[rng.range(i + 1)]);
        vector<int> removed(pool.begin(), pool.begin() + 2 + rng.range(min(N, 6) - 1));
        bool extracted[8] = {};
        for (int v : removed) extracted[v] = true;

        auto belongs = [&](const vector<int> &p) {
            vector<int> pos(N);
            for (int i = 0; i < N; ++i) pos[p[i]] = i;
            if (pos[removed[0]] + 1 != pos[removed[1]]) return false;
            int previous = -1;
            for (int v : p) {
                if (extracted[v]) continue;
                if (v <= previous) return false;
                previous = v;
            }
            return validOrder(p);
        };
        const double slope = 1.0 / max(1.0, Qsum + state.G);
        auto objective = [&](const vector<int> &p) {
            double gain, risk;
            fullGE(p, gain, risk);
            return slope * gain - .002 * risk - fullCost(p) * INV_B;
        };
        double optimum = -1e100;
        do {
            if (belongs(reference)) optimum = max(optimum, objective(reference));
        } while (next_permutation(reference.begin(), reference.end()));

        auto solution = forcedJoinOrder(state, removed, 1e9);
        if (optimum == -1e100) {
            assert(solution.empty());
            ++impossible;
        } else {
            assert(!solution.empty() && belongs(solution));
            assert(abs(objective(solution) - optimum) < 1e-11);
            ++feasible;
        }
    }
    printf("Exhaustive comparisons: %d feasible and %d infeasible neighborhoods\n", feasible, impossible);
}
