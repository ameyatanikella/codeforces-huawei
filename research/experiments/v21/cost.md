### 5. How expensive is a particular link?

The cheapest unconstrained order sorts by increasing O/pin, with zero-output agents first. For each pair this order realizes the smaller of the two possible products. Let H(o,p) be the sum over agents k of `min(o × pin[k], O[k] × p)`. Contracting u followed by v into an indivisible job gives the following exact extra cost in that relaxation.

```
H(Ou + Ov, pu + pv) - H(Ou, pu) - H(Ov, pv)
+ max(0, Ou × pv - Ov × pu)
```

The self terms in H cancel. The last term fixes the internal direction. Sorted prefix sums and binary search evaluate the formula for all ordered pairs in O(N² log N). It was checked against exhaustive enumeration on 672 ordered pairs, including zero outputs. Windows and precedence can already force expensive inversions. This quantity therefore need not equal the additional cost of that link under the real constraints. v21 uses 30% of its budget-normalized value for proposal pricing only. Final acceptance into the incumbent always uses the original objective.
