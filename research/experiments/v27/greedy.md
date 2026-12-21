## Greedy cost calculation

With precedence and position constraints relaxed, minimizing token cost is a weighted completion time problem. Place smaller O/P ratios first, comparing cross products to avoid rounding. For two adjacent agents u and v, forcing u before v incurs the positive part of O(u)P(v) − O(v)P(u). This follows from the same exchange formula used for blocks. Sorting attains every pair's cheaper orientation at once. Initial request charges and output charges are fixed.

To force **immediate** succession u then v, treat them as one job with their summed length and price. For any job or composite X define

$$
H(X)=\sum_k |O(X)P(k)-P(X)O(k)|.
$$

The exact extra cost in the free-order problem is

$$
\max(0,O(u)P(v)-O(v)P(u))+
\frac{H(u)+H(v)-H(u+v)}{2}.
$$

The first term fixes the order inside the composite. The second term charges every outside agent for having to be before both or after both. This follows by writing the smaller of two costs a and b as (a + b − |a − b|)/2. Contributions from k equal to u or v cancel in the second term. Binary search on sorted ratios and prefix sums evaluates H in logarithmic time.

An initial experiment used the wrong sign for the first term. Exhaustive enumeration caught the error. I discarded group 2 and reran it as group 13. The corrected formula passed all 840 directed pair comparisons on 35 instances of sizes two through eight. The strongest corrected mixture was effectively tied with v26b at −0.009 per 25 on 35 cases. Large weights lost up to 0.581 points. A good free-order cost formula alone gives a poor reason to discard a high-gain directed link when many decisions are already forced. v27 keeps the existing constrained position prices.
