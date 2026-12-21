# Routing v46

Run from the workspace root. Both original v38 sources remain unchanged. All local candidates start from the hash-checked readable v38. The scripts write into bin/v46_study and research/results/v46. The solver generator, token packer and counter instrumentation are shared with v44. See [experiment notes](notes.md) for the development panels.

## Reproduce the compact candidate

```bash
D=research/experiments/v46
B=bin/v46_study
R=research/results/v46
mkdir -p "$B" "$R"
shasum -a 256 -c research/results/v44/controls.sha256
bash "$D/compile.sh" v38_original v36d scorer
python3 research/tools/cf_local.py generate "$B/dev" --seed 46052634 --siblings 4 -j 3
python3 "$D/freeze.py"
bash "$D/compile.sh" release release_readable
python3 research/tools/cf_local.py generate "$B/hold" --seed 46270617 --siblings 4 -j 3
python3 "$D/six.py" confirm "$B/hold" 2.0 all release
python3 "$D/six.py" shadow research/experiments/research_v20/bench_shadow_holdout default all release
python3 "$D/report.py" confirm shadow
python3 "$D/audit_results.py" confirm shadow
bash "$D/validate.sh"
bash "$D/gnu23.sh" release
```

Use new tags for repeated timed runs. The panel runner resumes a tag only if the hashes and parameters match. The generated orders, manifests and scorer inputs are local artifacts under bin/v46_study. Validation uses Apple Clang and the optional offline GNU test uses an already cached Linux GCC 14.2.0 image. The latter is a compiler and sample check. Six workers are within half of the Mac's 18 physical cores. six.py pauses when external load exceeds 740% of one core or free memory drops below 25%.

## What to verify

* Candidate and compact program equivalence is checked by expanding all macros, followed by comparisons on a deterministic clock. The single Clang indentation warning at a compacted line break in the graph solver concerns the semicolon after break.
* audit.py uses exhaustive feasible orders and an independent set representation. It mixes four additional complete orders with forty-one partial histories, using random changed intervals and the normal capture code. It also checks that a root rejection consumes no capture slot.
* Window scoring uses eight 16-bit lanes. With at most 500 positions, shifted window bounds fit within signed 16 bits. The maximum allowed distance is eight and the weight is capped at twenty. Products fit in each lane. A masked final read fits in the zero-initialized 528-element arrays.
* All archived fragments are proposals. The solver checks original validity, budget and the full unmodified objective before replacing an incumbent. Hashed sets and bounded lists may omit candidates.
