# Routing experiments based on original v38

[Scorecard](../../results/analyses/v44_analysis.md) · [Source change](relative_to_original.diff) · [Dual bound](dual.md) · [Fixed-work design](stepmeta.md)

All commands below run at repository root. The published v44 is tagged `cachedCompass` in the raw measurements. It evaluates multiple block lengths at a sampled cut. It uses the original window checks on every continuation. The code in `compass.inc` plus the edits in `compass.py` produce the new proposal. `produce.py` and `pack.py` generate compact source from the locked original and check expansion against the readable program.

```sh
D=research/experiments/v44
B=bin/v44_study
R=research/results/v44
shasum -a 256 -c "$R/controls.sha256"
python3 "$D/produce.py" cachedCompass
cmp versions/compact/v44.cpp "$B/cachedCompass.cpp"
python3 "$D/same.py" "$B/cachedCompass.cpp"
bash "$D/compile.sh" scorer v38_original v36d cachedCompass
bash "$D/check_release.sh" v44
python3 "$D/panel.py" show fresh1 idle_shadow shared_shadow stepShadow
python3 "$D/stats.py" fresh1 idle_shadow shared_shadow stepShadow
```

Use fresh tags for new panels. The normal driver supplies the exact controls and a repeat automatically. It skips blocks with competing heavy CPU use. Every reported score is calculated by the independent local scorer. See [timed runs](queues.txt), [work-limited runs](step_commands.txt) and [supplemental runs](shared_commands.txt). A saved manifest in each tag directory records input and executable SHA-256 values, parameters and order of the arms. The held-out 100 cases in `fresh1` use seed 443859731. The 25 cases in `idle_shadow`, `shared_shadow` and `stepShadow` are the same archived files.

`official.py` checks the submitted source hash, 25 individual results and the sum after rounding each score to three decimal places. Its optional append operation verifies the ledger prefix and prevents conflicting duplicate labels. It has no network access.
