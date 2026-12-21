
## Files and reproduction

[Chronos](../../versions/chronos.cpp) is 64,928 bytes with CRLF and [ArcMarket](../../versions/arcmarket.cpp) is 64,937. Both fit the 65,536 byte limit. GCC 13.2 and 14.2 built both sources in C++20 and C++23 in offline containers. Fixed-clock checks on two examples and 25 modeled inputs gave [27 matches for Chronos](../experiments/mosaic/parity2.log) and [27 each for ArcMarket and Mosaic](../experiments/mosaic/parity.log). The standalone source checks included five inputs per build. The [hashes](../experiments/mosaic/sha256.log) identify the original and candidate sources. Peak usage during the packed screen was 87.52 MiB for Chronos and 42.36 MiB for ArcMarket.

Run from the workspace root with unused tags for new comparisons. The three archived comparisons already exist. Their logs can be regenerated using the final two commands without rerunning the solver.

```bash
D=research/experiments/mosaic
bash "$D/build.sh" v38 v36d chronos
bash "$D/test.sh" fresh_wide wide deep:chronos,DEGREE=16,PRICE=.9,STEPS=14
bash "$D/confirm.sh" fresh_packed chronos arcmarket
python3 research/experiments/quarry/equivalence.py chronos arcmarket
python3 "$D/report.py" mosaic100 market100 chronos100
python3 "$D/sanity.py"
```
