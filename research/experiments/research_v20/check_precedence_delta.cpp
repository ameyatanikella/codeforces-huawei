#define main densegate_main
#include "v17dg.cpp"
#undef main
#include "precedence_delta.inc"

#include <cassert>

static int defects(const State &s) {
    int count = 0;
    for (int v = 0; v < N; ++v)
        for (int u : succ[v]) count += s.pos[v] > s.pos[u];
    return count;
}

int main() {
    RNG rng(52271731);
    int checked = 0;
    for (int size : {3, 7, 20, 100, 500}) {
        N = size;
        O.assign(N, 0);
        PIN = POUT = O;
        SR.assign(size_t(N) * N, 0);
        pred.assign(N, {});
        succ.assign(N, {});
        for (int u = 0; u < N; ++u)
            for (int v = u + 1; v < N; ++v)
                if (!rng.range(max(1, N / 12))) {
                    succ[u].push_back(v);
                    pred[v].push_back(u);
                }
        vector<int> identity(N);
        iota(identity.begin(), identity.end(), 0);
        State state;
        state.init(identity);
        for (int trial = 0; trial < 4000; ++trial) {
            Move m;
            m.a = rng.range(N - 1);
            m.c = m.a + 1 + rng.range(N - m.a - 1);
            m.type = trial % 2;
            m.b = m.a + 1 + rng.range(m.c - m.a);
            int before = defects(state), predicted = precedenceDelta(state, m);
            if (m.type) applySwap(state, m);
            else applyBlock(state, m);
            assert(defects(state) == before + predicted);
            if (trial % 80 == 0) state.init(identity);
            ++checked;
        }
    }
    printf("Exact precedence delta verified on %d swaps and rotations\n", checked);
}
