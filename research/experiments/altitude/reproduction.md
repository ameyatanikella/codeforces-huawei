
### Reproduction

Run the following from the project root on a machine with 18 physical cores. Use new run names on subsequent launches. The scripts refuse to replace previous timing runs. Results vary with scheduling.

```bash
D=research/experiments/altitude
bash "$D/confirm.sh" repeat_ascent v39b altitude updraft sundial
bash "$D/separate.sh" repeat_aloft v39b altitude updraft
bash "$D/final.sh" repeat_glide v39b altitude glide
python3 "$D/paired.py" repeat_ascent repeat_aloft repeat_glide
python3 research/experiments/quarry/equivalence.py v39b altitude updraft glide
python3 "$D/verify_selection.py"
```

This comparison uses all 25 families. The first two panels have both new constructors as separate competitors. The third tests the combined version directly against Altitude. Score differences apply to the modeled cases, and testing on real preliminary and system-test instances requires the contest judge.
