# Change which links look weak without changing any completed score

The v36d repair code checks the three joins made by a rotation and works on the weakest one. A low score on a link may reflect poor options at both ends. Reassign the relative contributions of the nodes to separate the effects.

Add a dummy to close the path, assigning zero to the two new directed edges, and use the existing rounded linear merit W. Subtract an integer amount r[i] on every outgoing and c[i] on every incoming link of job i, including dummy links. Every closed route now loses exactly the same sum of all r[i]+c[i]. Each two-edge replacement (u,x) (v,y) → (u,y) (v,x) also has exactly the same value in each representation. Isolated links can rank differently.

Set r,c using the respective endpoint prices and an additional signed job potential. The potential uses the determinant O[i] Sum(P) − P[i] Sum(O), the token charge associated with moving i from the end to the start, divided by the budget and scaled to the units of W. The determinant changes sign under time reversal and resource exchange. Use +potential on outgoing links and −potential on incoming links. A high output, low price job placed before a low output, high price job then appears less favorable. Rounding applies to a whole row or column offset. The original floating-point gains, costs, risks, windows and the inner continuation logic still determine acceptance.

Compare g0 setup only, g1 using the static table, g2 combined, g3 only the determinant, g4 only endpoint prices, g5 only rows, g6 only columns, g7 alternating rows and columns, g8 alternating raw and combined, g9 cycling all four, ga and gb reverse signs. Measure repair entries and all score factors. Run pricepanel37.sh on two draws for all 25 families with seed 3750164260 and shuffle 440739, paired with the submitted v36d. Validate exact invariance on complete paths and crossed pairs before timing. Counterfactual partial rankings in that test use randomized data solely to check that the intervention is active.

## Measured results

In the [50-input screen](../../results/v37/prices37_primary.md), nine of the eleven active variants were ahead of v36d. The mean was +0.1163 per 25. Selecting on the other draw reduced this to +0.0467. The static score table g1 gained +0.2279, almost matching the rotating version g9 at +0.2318. Against the instrumented guard control, those differences were just +0.0538 and +0.0577. The active variants averaged −0.0578 against that control. The full treatment g2 lost 0.0502 against v36d. All outputs passed. None of the tested changes passed the multiple comparisons check.

This distinguishes two effects. Rounding a static weak-link score at a fixed slope can change which element the search treats as weak. The extra row and column charges did not reliably improve on that choice. Retain the static score in the list of possible controls.
