import hashlib
from pathlib import Path

root = Path("../../..")
D = Path("../../../bin/v36_study")
for trial, asc in (("v36", "v36"), ("v36b", "guardpacked")):
    a = (root / "versions/compact" / (trial + ".cpp")).read_bytes()
    b = (D / (asc + ".cpp")).read_bytes()
    assert a == b or a == b.replace(b"namespace std;using ll", b"namespace std; using ll", 1)
    print(
        trial,
        len(a),
        a.count(b"\n"),
        hashlib.sha256(a).hexdigest(),
        len(b),
        hashlib.sha256(b).hexdigest(),
    )
p = Path("../../results/analyses/v36b_analysis.md")
raw = p.read_text()
a = raw.index("The [single-file")
b = raw.index("## Change to the search")
first = """The latest G++20 and G++23 runs reported immediately after the [v36b release](../../versions/compact/v36b.cpp) are attributed to v36b. [Readable C++](../sources/former_names/solver_v36b.cpp) and [individual results](v36b_official.csv) are preserved. The strongest official score is still **912.0213316607** for v36 G++23, 1.9786683393 short of 914. Only the user submits.

| Run | Official score | Change vs v27b | Change vs v36 on same compiler | W/L/T vs v36 | Max ms | Max MB |
|---|---:|---:|---:|---:|---:|---:|
| v36b G++20 | 911.6772644467 | −.0503773394 | −.1571524146 | 12/12/1 | 4,671 | 33 |
| v36b G++23 | 911.9309944724 | +.2033526863 | −.0903371883 | 11/12/2 | 4,640 | 33 |

V36b averaged 911.80412945955 vs 911.92787426100 for v36. The average change was −.12374480145 (paired SE .15367 across the 25 cases, averaging both compilers within a case). Both runs lost on 2, 8, 15, 17 and 21 against the corresponding v36. These five changes totaled −.20851 on average. Both runs gained on 4, 6, 7, 13 and 19, for +.14632. The remaining observations had mixed signs or ties. Against v27b, cases 4, 10 and 23 still lost .51026 combined while all other cases gained .58675. The G++23 vs G++20 difference of +.25373 has a paired SE of .23138. All 50 tests were OK.

Picking the best known version separately for every case in hindsight gives 913.1248327084. Even this selection falls short of the target. The local 200-case average predicted +.18633 over v36, while the 25-case full comparison predicted +.43430. Both changes had the wrong sign in the aggregate on Codeforces. Their profile-level correlations with the official change were +.306 and −.038. See [the calculation](../experiments/v36/post36b.log), [v36 official comparison](v36_official.csv) and [the benchmark redesign](../experiments/cf_local/protocol.md).

"""
raw = raw[:a] + first + raw[b:]
raw = raw.replace(
    "The submission is 64,785 bytes with 72 line feeds, or 64,857 bytes after CRLF conversion.",
    "The archived build is 64,785 bytes with 72 line feeds, or 64,857 bytes after CRLF conversion. The working copy now has one additional space after the namespace directive, for 64,858 bytes with CRLF. The original archive is preserved.",
)
raw = raw.replace("The SHA-256 of the submission is", "The SHA-256 of the frozen build is")
p.write_text(raw)
