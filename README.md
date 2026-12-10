*This project has been created as part of the 42 curriculum by spuschma and paziehen.*

# Description

## Algorithms


### Simple strategy: greedy insertion ($O(n²)$)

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

### Medium strategy: K-sort ($O(n \sqrt n)$)

**Idea.** We keep rotating stack a and look for the i-th smallest element, accepting elements up to k bigger.
When we find an acceptable element we push it to b and increment i. If the element is below i, we also rotate it down to the bottom of b.
This way we have bigger values further out from the center and thereby closer to the edges where it can be pushed to a.
As soon as we moved everything to b, we start inserting the elements back to a, starting with the biggest. Because of the way we pushed them to b initially, the biggest can't be far from the edge.
One small optimization is that if the 2nd biggest element is closer than the biggest, that one will be pushed and after pushing the biggest, `sa` will be executed to set the order right again.

**Why it is $O(n\sqrt n)$.**
Push phase: The window always contains k+1 elements that are still in a. This means one full rotation of a moves k+1 elements to b. So we have $\frac{n}{k}$ sweeps taking in total $\leq \frac{n^2}{k}$ ops.

Pull phase: The current highest element on b is always within k elements of the edge. Moving that element therefor means at most k ops. Moving n elements therefor has an upper bound of $O(nk)$.

k grows like $\sqrt(n)$.

All together that is $\frac{n^2}{k} + nk \text{ with } k \in \Theta(\sqrt n)$. Thus $O(n\sqrt n)$.

### Complex strategy: 3-Way Quick Sort with DP for finding ideal Pivots ($O(n \log n)$)

#### Basic Concept
We treat each end of each stack as one location, giving us 4. This means that from every location we can push to 3 others.
We then split the current chunk into low, middle and high numbers, (pivots determined by DP described below) pushing each part into its own location.
When we recursively split the largest chunk until it has less than K_LEAF elements.
At this point the leaf solver finds the ideal path from that location and permutation of relative ranks to having all elements sorted at the top of a.

#### Dynamic Programming for finding Pivots
Instead of splitting the chunk into equal thirds we use Dynamic Programming to determine the ideal split (ignoring later optimization).
The rational behind that is that moving to different locations has different costs associated with it. Moving from A_BOT to A_TOP for example takes only one op (rra), while moving the same element to B_BOT takes 3 (rra, pb, rb).
DP now calculates the ideal split for n elements starting by n=1 for every location. Only after figuring it out for all 4 locations n is incremented. 
Up to n=K_LEAF it takes the average cost of moving n elements sorted to the top of a suing the leaf solver.
After that the cost is calculated by trying every split and adding the previously calculated costs for each part at its destination location.

**Runtime and Performance improvements of DP.** The naive version of this DP would run in $O(n^3)$ steps (not operations!). While the subject doesn't care about runtime and at n=500 a few seconds are acceptable, decreasing the runtime complexity makes the algorithm work for larger n in reasonable time.
Luckily there is a very simple way of getting it down to $O(n^2)$. Along with computing the 3-Way split, we also compute the ideal 2-Way split as if we only had low and mid parts available.
Those can the be used by later cells, only splitting into two again, between the pre calculated ideal 2-Way and the high part. This way each part only compares at most $n$ options, $n$ times.
This results in a runtime of $O(n^2)$ which in practice executes in ms for n=500 and very reasonable time for large n.

#### BFS Leaf Solver
At the end of each recursive call of splitting chunks there needs to be a critereum when to stop.
The naive approach is to top once there is only one element, since that is naturally sorted.
A little more interesting is to stop at 2 elements and swap them if necessary.
The same idea we can take further, by increasing the amount if elements and storing how to idealy solve them to the top of a.
For this I have implemented a Breadth First Search (BFS) algorithm, exploring every possible permutation of k elements at all 4 locations and finding the fastest way to our goal (sorted at the top of a)
Because every operation has an operation that exactly undoes it, the cost from the goal to any state is the same as from the state to the goal.
This means we can start at the goal and try all 11 ops, storing what state we've reached with which cost.
After that we can start at each of those states and see where we end up tying all the 11 ops.
If it is a new state we store it with cost 2. If its a state we already reached (by nature with lower or equivilant cost) we ignore it.
We keep going with this approach until we have found every permutation of K_LEAF leafs.

#### Complexity
Ops per layer: On every layer of splitting every element is moved one with a max of 3 ops. This is at most 3n ops per layer. 
Number of layers: Since the DP is a minimization of ops and equal thirds is one of the options, it can never we worse than if we chose equal thirds. Even with equal thirds there would only be O(log n ) layers.
This gives O(n log n) ops even before taking advantage of leaf-solving, DP or any merge-passes we do later. All of them are garantued to only produce improvements.

#### Concrete upper bound for n=500
We can do better than just an asymptotic upper bound if we look at n=500 specifically.
Here is a simple proof that the number of operations will always be below 5500 for n=500 and the program configured with K_LEAF = 7:

1. **Splitting:** The pivoting plan only depends on n, not the permutation of ranks. For a fixed n of 500 the split results in 78 leafs and costs exactly 2666 (for every split level we calculate part size x route length for every split).
2. **Solving the Leafs:** Each of the 78 leafs have at most 7 elements. From the BFS distance table we can read that there is no permutation of 7 elements on any location that takes more than 20 steps to solve onto the top of a. Therefor, solving the leafs can at most take $78 \cdot 20$ steps.
3. **Total:** This results in $2666 + 78 \cdot 20 = 4226$ operations as an upper bound for n=500 . $\square$ 

Later optimizations only improve the total.

Tighter bounds (including < 4000) can be proofen with a bit more effort but because 4226 s already far below 5500 i will leaf it at that.

Note that this proof does only apply to the complex algorithm. Should the adaptive version choose the medium or even simple algorithm, the bound doesn't apply.


### Benchmark mode

`--bench` prints a report to **stderr** after the operations are printed to
stdout

Example (`./push_swap --bench --simple 4 67 3 87 23`):

    [bench] disorder: 40.00%
    [bench] strategy: Simple / O(n²)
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

### Requirements

- A C compiler lie `cc`
- `make`

### Compilation

From the repository root run:
```sh
make        # builds libft, then the push_swap executable
make clean  # removes object files
make fclean # removes object files and the executable
make re     # fclean followed by all
```

### Usage

```sh
./push_swap [strategy] [--bench] <numbers...>
```
Numbers can be given as seperate arguments or as a quoted string with spaces in between the numbers. The program then prints the operations, one per line, to stdout. Nothing is printed for an empty input or a already sorted one.
In benchmark mode the report gets printed to stderr.

| Flag         | Strategy                                           |
|--------------|----------------------------------------------------|
| `--simple`   | Greedy insertion, O(n²)                            |
| `--medium`   | K-Sort, O(n√n)                                     |
| `--complex`  | Quicksort with DP-chosen pivots, O(n log n)        |
| `--adaptive` | Chooses a strategy from the input's disorder       |
| *(none)*     | Same as `--adaptive`                               |
| `--bench`    | Prints a report to stderr after the operations     |

In adaptive mode, input with less then 20% uses Simple, input below 50% uses Medium and anything above uses Complex.
Invalid Inputs prints `Error` followed by a newline. Invalid inputs include non-numeric inputs, duplicates and values outside the `int` range.

# Resources
