*This project has been created as part of the 42 curriculum by spuschma and paziehen.*

# Description

## Algorithms

The most important thing to understand for this to make sense is that $O()$ notation is an upper bound. There are other notations like $\Theta()$ that are sharp bounds. What that means is that everything in $O(n\log{n})$ is also in $O(n \sqrt{n})$ and $O(n^2)$.

### Simple strategy: greedy insertion (O(n²))

**Idea.** Keep stack B sorted in descending order, then bring everything
back to A in order. At each step, insert whichever element of A is cheapest
to move.

**Steps.**
1. If the stack is already sorted, do nothing. Sizes 2 and 3 are solved
   directly with a small case table.
2. Push two elements from A to B as seeds.
3. While more than three elements remain in A:
   - For every element of A, find its target position in B: the position of
     the largest value smaller than it, or the maximum of B if none exists.
   - Compute the rotation cost for both stacks.
   - Move the cheapest element, rotate both stacks into place and spush.
4. Sort the remaining three elements in A.
5. Push everything back from B. Each element goes above its target in A,
   which is the smallest larger value, or the minimum if none exists.
6. Rotate A so the minimum is on top.

**Why it is O(n²).** For each of the n elements, we scan all remaining
elements of A, and finding a target is itself a scan of B. That is n rounds
of O(n) work.

**Measured results.**  Sorted input produces 0 operations. Before optimization
on 100 random values, the runs averaged 630 operations, and on 500 random
values, 5958 operations.
After optimization, runs for 100 random values averaged 582 operations, and
on 500 random values, 5338 operations.

### Benchmark mode

`--bench` prints a report to **stderr** after the operations are printed to
stdout

Example (`./push_swap --bench --simple 4 67 3 87 23`):

    [bench] disorder:  40.00%
    [bench] strategy:  Simple / O(n²)
    [bench] total_ops: 9
    [bench] sa:  1  sb:  0  ss:  0  pa:  2  pb:  2
    [bench] ra:  0  rb:  0  rr:  0  rra:  4  rrb:  0  rrr:  0

**How it works.**
- The total is the length of the recorded operation list.
- The per-operation counts come from one pass over that list, with a count
  array indexed by the operation enum. The counts sum to the total.
- Disorder is stored as hundredths of a percent and printed with two
  decimals.
- The strategy line shows the chosen strategy and its complexity class. In
  Adaptive mode it shows the strategy the selector picked.
- Output goes through `printferr`, our own formatter which is a truncated
  [ft_printf](https://github.com/paulischmauli/ft_printf) with fd set to 2.

# Instructions

# Resources
