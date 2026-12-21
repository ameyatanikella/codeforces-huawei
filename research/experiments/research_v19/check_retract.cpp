#define main experimental_solver_main
#include "exp4.cpp"
#undef main

#include <cassert>

int main() {
    long checked[5] = {};
    RNG rng(462683599);
    for (int size : {5, 16, 100, 500}) {
        N = size;
        lo.assign(N, 0);
        hi.assign(N, N - 1);
        O.resize(N);
        PIN.resize(N);
        POUT.resize(N);
        SR.resize(static_cast<size_t>(N) * N);
        for (int i = 0; i < N; ++i) {
            O[i] = rng.range(50001);
            PIN[i] = rng.range(10001);
            POUT[i] = rng.range(10001);
        }
        for (auto &edge : SR) edge = rng.range(100001) | (rng.range(1001) << 17);
        vector<int> order(N);
        iota(order.begin(), order.end(), 0);
        makeCandidates();
        State state;
        state.init(order);
        for (int trial = 0; trial < 50000; ++trial) {
            ARM = trial % 2 ? 2 : 6;
            if (trial % 1000 == 0) refreshSeams(state);
            Move move;
            if (!propose(state, rng, move, 12) || !move.ret) continue;

            const int direction = move.ret;
            const int from = state.p[direction == 1 ? move.a - 1 :
                                     direction == 2 ? move.b - 1 : move.c];
            const int to = state.p[direction == 1 ? move.b :
                                   direction == 2 ? move.c + 1 : move.a];
            if (!retractJoin(move)) continue;
            assert(0 <= move.a && move.a < move.b && move.b <= move.c && move.c < N);
            deltaBlock(state, move);
            applyMove(state, move);
            assert(state.pos[to] == state.pos[from] + 1);
            assert(state.cost == fullCost(state.p));
            ll gain, risk;
            fullGEi(state.p, gain, risk);
            assert(state.Gi == gain && state.Ei == risk);
            ++checked[direction];
        }
    }
    for (int direction = 1; direction <= 4; ++direction) {
        assert(checked[direction] > 0);
        printf("Direction %d: %ld verified retractions\n", direction, checked[direction]);
    }
}
