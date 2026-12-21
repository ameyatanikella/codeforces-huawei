# Routing v27 and the path to 914

**Keep v26b with GNU G++20 as the official reference.** Its verified judge total is 911.5375963054. The two candidates are v27 and its faster implementation v27b. v27 gained 0.0574 per 25 on the full 170-case local comparison, was effectively tied on the 100 closest modeled cases, and lost 0.0539 on the 25 default-time cases. These results do not establish an improvement against v26b. v27b gained 0.0376 per 25 across a separate 70-case comparison, with a standard error of 0.1618. No new version was submitted.

The most useful change was distinguishing a single poor connection that can be repaired from a bad move overall. The solver can now explore a temporarily poor connection and remember unsuccessful repairs by their endpoints. The next hard problem is choosing repairs that preserve collaboration. On the modeled inputs, reductions in risk were nearly canceled by losses in gain. The experiments below separate that search problem from the mathematical cost bound and from compiler effects.

## How much needs to change

A uniform relative improvement of about 0.270% would take 911.5376 to 914. Holding the other terms fixed, this would require saving roughly 0.270% of the budget on every test, cutting cumulative risk by about 1.35 on every test, or increasing Q + G by about 0.270%. Some tests have very little flexibility. If gains are concentrated on the remaining cases, those cases have to contribute more. This calculation gives a scale for evaluating future changes.
