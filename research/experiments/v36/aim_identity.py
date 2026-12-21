"""For a unit transfer check both possible meeting positions by constructing the order."""


def move(n, a, b, side, length):
    i = a + 1
    j = b
    k = j + length if side else i - length
    l, m, r = sorted([i, j, k])
    x = list(range(n))
    assert min(l, m - l - 1, r - m - 1, n - r) >= 0
    y = x[:l] + x[m:r] + x[l:m] + x[r:]
    assert y.index(a) + 1 == y.index(b)
    return y.index(a)


def run():
    ties = tries = middle = 0
    for n in range(2, 35):
        for a in range(n):
            for b in range(n):
                if a == b or a + 1 == b:
                    continue
                x = move(n, a, b, True, 1)
                y = move(n, a, b, False, 1)
                assert x == a - (a > b) and y == b - (a < b)
                for target in range(n - 1):
                    s = 0 if a == b + 1 else (2 * target + 1 - a - b) * (a + 1 - b)
                    assert (s == 0) == (abs(x - target) == abs(y - target))
                    assert (s > 0) == (abs(x - target) < abs(y - target))
                    ties += not s
                    tries += 1
                    if b < a:
                        for way in (0, 1):
                            k = a - target if way else target - b + 1
                            p = move(n, a, b, way, min(a - b, max(1, k)))
                            assert p == min(a - 1, max(b, target))
                            middle += 1
    print("side comparisons", tries, "ties", ties, "exact inverse placements", middle)


if __name__ == "__main__":
    run()
