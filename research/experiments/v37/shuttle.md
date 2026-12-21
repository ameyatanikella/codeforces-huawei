# Rotations coupled to one long move

Compare with the submitted v36d. Use only one incumbent and one ongoing trajectory. The new neighborhood can replace all links in an interval at once, without requiring intermediate rotations to be legal or individually acceptable.

## Strict example

Start from 1 2 3 4 5 6 7 with equal outputs, prices and capabilities, full windows, no risk and no dependencies. Give the six original links 60 each. Give 7 → 2 a gain of 54, then 2 → 1, 1 → 4, 4 → 3, 3 → 6, 6 → 5 a gain of 64 each. Give zero to the rest.

| Class of route | Gain | Points |
|---|---:|---:|
| Start | 360 | 73.2349796889 |
| Best of 182 distinct block exchanges, rotations and rotations around a shared boundary | 358 | 73.0286839715 |
| 7 2 1 4 3 6 5 | 374 | 74.6790497109 |

The last route moves the final agent ahead of three consecutive pair rotations. It is the unique best of 5,040 permutations. The original large-instance single moves have a strict barrier on this example. The complete solver can also use repair chains and annealing, and its tiny-instance path enumerates this small case. This example tests reachability of the new move. See witness37.py and [scorer input](witness/cross.in).

## Recurrence

Inside a corridor of length n, pick a terminal block P of length p, starting at z = n − p. Choose any earlier position i for the block. Partition the crossed part [i,z) into singleton jobs or rotations. For a rotation [a,b) [b,c), put the second block first. All positions in the first block shift forward by p+c−b, all the others by p−(b−a). Prefixes of window charges for possible shifts give the exact new penalty. Precedence can break only between the moved terminal block and a crossed predecessor or between the two blocks of a rotation.

Use D(A,B) = O(A) PIN(B) − PIN(A) O(B), with sums over each block. Moving P in front of the crossed interval adds D(P,[i,z)) to the bill. Each rotation adds D([b,c),[a,b)). All other pairs keep their original order. For link accounting, charge each new edge the difference from the old edge entering its destination. The far exterior destination is included. A label at a indexed by x = b−a stores the best completion ignoring the incoming edge to job b. Thus the single preceding link sees a known endpoint. For a singleton use x=0 and c=a+1. Combine with every permitted first endpoint of the label at c. At c=z the next vertex is the exterior one. Check the terminal block once per possible starting point. Reconstruct the best linearized candidate. Reevaluate integer cost, quality, risk, window penalty and the actual acceptance draw.

For the reverse direction swap price and output sums, predecessors and successors, and transpose directed links. A pair i before j costs O(i) PIN(j). In reverse, j before i costs PIN(j) O(i). The unmodified terms independent of order cancel in both. The candidate is always recorded in the original direction.

## Test

Run checkshuttle.sh asan, then shuttlepanel.sh from the v36 experiment directory. The scripts compare exhaustive reconstructions and run 50 previously unused physical cases from seed 9037254791, shuffle 650825. The primary arm s1 chooses both directions. s0 disables the new procedure. s2 and s3 use opposite orientations. s4 has only the terminal block move. s5 has only the consecutive rotations. Other rows test a wider corridor, one-agent movement, later and stronger optimization, increased frequency, uniform endpoint choice and increased noise. Compare every row with exact v36d on the same inputs and retain controls for work rate. Score invalid attempts as zero.

## Measurements

Both normal and sanitizer builds passed 3,120 comparisons on 528,803 proposed outcomes. The 50-case screen returned 850 valid outputs including the controls. Of the 39,467 calls to the main setting, 914 committed, 407 combined a move with a rotation and 125 combined it with at least two rotations. This excludes the two tiny cases that use a separate search.

The main setting averaged −0.0387 per 25 against v36d. The 11 active settings averaged +0.0056. With selection on one draw and evaluation on the other the result was +0.0310. The most randomized variant sb gained +0.1838 in this screen, with 95% interval −0.2463 to +0.6219. The version with this intervention turned off gained +0.1335. The control gap and the uncertainty make this insufficient for promotion. See [the matched table](../../results/v37/shuttle37_primary.md) and [action counts](shuttle37_actions.csv).
