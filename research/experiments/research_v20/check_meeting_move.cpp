#define main meeting_solver_main
#include "dg_meet.cpp"
#undef main

#include <cassert>

int main() {
    RNG rng(41637721);
    int checked = 0;
    for (int size : {4, 7, 30, 100, 500}) {
        N = size;
        O.resize(N);
        PIN.resize(N);
        POUT.resize(N);
        SR.resize(size_t(N) * N);
        pred.assign(N, {});
        succ.assign(N, {});
        lo.resize(N);
        hi.resize(N);
        for (int u = 0; u < N; ++u) {
            O[u] = rng.range(50001);
            PIN[u] = rng.range(10001);
            POUT[u] = rng.range(10001);
            lo[u] = max(0, u - rng.range(N));
            hi[u] = min(N - 1, u + rng.range(N));
            for (int v = u + 1; v < N; ++v)
                if (rng.range(N) == 0) {
                    succ[u].push_back(v);
                    pred[v].push_back(u);
                }
        }
        for (auto &edge : SR) edge = rng.range(100001) | (rng.range(1001) << 17);
        vector<int> identity(N);
        iota(identity.begin(), identity.end(), 0);
        State reference;
        reference.init(identity);
        State soft = reference;
        WindowPenalty windows;
        fill_n(windows.multiplier, N, 4);
        windows.init(soft);
        auto neverReject = [](int) { return false; };
        for (int trial = 0; trial < 4000; ++trial) {
            Move move;
            move.type = 2 + rng.range(2);
            move.a = rng.range(N - 3);
            move.c = move.a + 3 + rng.range(N - move.a - 3);
            move.b = move.a + 2 + rng.range(move.c - move.a - 2);
            const int u = reference.p[move.type == 2 ? move.a : move.c];
            const int v = reference.p[move.type == 2 ? move.c : move.a];
            State result = reference;
            deltaMeeting(result, move);
            applyMove(result, move);
            assert(result.pos[u] + 1 == result.pos[v]);
            assert(fullCost(result.p) == result.cost);
            ll gain, risk;
            fullGEi(result.p, gain, risk);
            assert(gain == result.Gi && risk == result.Ei);
            assert(feasibleMeeting(reference, move) == validOrder(result.p));
            if (validOrder(result.p)) reference = std::move(result);

            int diff = windows.delta(soft, move, windows.before(move), neverReject);
            if (diff != WindowPenalty::forbidden) {
                deltaMeeting(soft, move);
                applyMove(soft, move);
                windows.update(soft, move, diff);
                int total = 0;
                for (int k = 0; k < N; ++k)
                    total += 4 * WindowPenalty::distance(soft.p[k], k);
                assert(total == windows.total);
            }
            ++checked;
        }
    }
    printf("Meeting move score, feasibility and window deltas checked on %d proposals\n", checked);
}
