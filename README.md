*This project has been created as part of the 42 curriculum by spuschma and paziehen.*

# Description

`push_swap` is a sorting project from the 42 curriculum. The program receives a list of unique integers and sorts the using two stacks, **a** and **b** and a limited set of operations, which are `sa`, `sb`, `ss`, `pa`, `pb`,
`ra`, `rb`, `rr`, `rra`, `rrb` and `rrr`. It then prints, line by line, the shortest sequence of operations.

### Overview

The input is first converted into to their respective ranks.
For example:

```text
1 3 5 7 9
```
would become:

```text
1 2 3 4 5
```
A disorder calculator then measures  how far the input is from sorted, from 0% (sorted) to 100% (reversed). Then one of four strategies gets selected with a flag.
- **Simple** (`--simple`): greedy insertion, O(n²).
- **Medium** (`--medium`): k-sort, O(n√n).
- **Complex** (`--complex`): a three-way quicksort whose splits come from
  dynamic programming, O(n log n).
- **Adaptive** (`--adaptive`, also the default): picks Simple, Medium or
  Complex from the measured disorder.

Every strategy only changes the stack and records the move. Before printing the program verifies the result so a invalid sequence never reaches stdout.

With `--bench`, the program also prints a report to stderr: the disorder, the chosen strategy and its complexity class, the total operation count, and a count for each of the eleven operations. Because it goes to stderr, the
operations can still be piped into the checker.

## Algorithms

### Simple strategy: greedy insertion ( $O(n^2)$ )

**Idea:** Keep stack B sorted in descending order, then bring everything back to A in order.
At each step, insert whichever element of A is cheapest to move.

**Steps:**
1. If the stack is already sorted, do nothing.
   Sizes 2 and 3 are solved directly with a small case table.
2. Push two elements from A to B as seeds.
3. While more than three elements remain in A:
   - For every element of A, find its target position in B: the position of the largest value smaller than it, or the maximum of B if none exists.
   - Compute the rotation cost for both stacks.
   - Move the cheapest element, rotate both stacks into place and push.
4. Sort the remaining three elements in A.
5. Push everything back from B.
   Each element goes above its target in A, which is the smallest larger value, or the minimum if none exists.
6. Rotate A so the minimum is on top.

**Why it is $O(n^2)$:**
The op complexity is $O(n^2)$ because we move n elements, rotating at most n times per.
Then we move them back with at most n moves again.
This leaves us with $O(n^2)$ operations.

**Measured results:**
Sorted input produces 0 operations.
Before optimization on 100 random values, the runs averaged 630 operations, and on 500 random values, 5958 operations.
After optimization, runs for 100 random values averaged 586  operations, and on 500 random values, 5397 operations.

### Medium strategy: K-sort ( $O(n \sqrt n)$ )

**Idea:** We keep rotating stack A and look for the i-th smallest element, accepting elements up to k bigger.
When we find an acceptable element we push it to B and increment i.
If the element is below i, we also rotate it down to the bottom of B.
This way we have bigger values further out from the center and thereby closer to the edges where it can be pushed to A.
As soon as we moved everything to B, we start inserting the elements back to A, starting with the biggest.
Because of the way we pushed them to B initially, the biggest can't be far from the edge.
One small optimization is that if the 2nd biggest element is closer than the biggest, that one will be pushed and after pushing the biggest, `sa` will be executed to set the order right again.
Since for $n < 40$ Insertion-Sort is better, we fall back to it below $n = 40$.

**Why it is $O(n \sqrt n)$:**

**Push phase:** The window always contains k+1 elements that are still in A.
This means one full rotation of A moves k+1 elements to B.
So we have $\frac{n}{k}$ sweeps taking in total $\leq \frac{n^2}{k}$ ops.

**Pull phase:** The current highest element on B is always within k elements of the edge.
Moving that element therefore means at most k ops.
Moving n elements therefore has an upper bound of $O(nk)$.

k grows like $\sqrt{n}$.

All together that is $\frac{n^2}{k} + nk \text{ with } k \in \Theta(\sqrt n)$.
Thus $O(n \sqrt n)$.

### Complex strategy: 3-way quick sort with DP for finding ideal pivots ( $O(n \log n)$ )

#### Basic concept

We treat each end of each stack as one location, giving us 4.
This means that from every location we can push to 3 others.
We then split the current chunk into low, middle and high numbers, (pivots determined by DP described below) pushing each part into its own location.
When we recursively split the largest chunk until it has `K_LEAF` elements or less.
At this point the leaf solver finds the ideal path from that location and permutation of relative ranks to having all elements sorted at the top of A.

#### Dynamic programming for finding pivots

Instead of splitting the chunk into equal thirds we use Dynamic Programming to determine the ideal split (ignoring later optimization).
The rationale behind that is that moving to different locations has different costs associated with it.
Moving from `A_BOT` to `A_TOP` for example takes only one op (`rra`), while moving the same element to `B_BOT` takes 3 (`rra`, `pb`, `rb`).
DP now calculates the ideal split for n elements starting by $n = 1$ for every location.
Only after figuring it out for all 4 locations n is incremented.
Up to $n =$ `K_LEAF` it takes the average cost of moving n elements sorted to the top of A using the leaf solver.
After that the cost is calculated by trying every split and adding the previously calculated costs for each part at its destination location.

**Runtime and performance improvements of DP:**
The naive version of this DP would run in $O(n^3)$ steps (not operations!).
While the subject doesn't care about runtime and at $n = 500$ a few seconds are acceptable, decreasing the runtime complexity makes the algorithm work for larger n in reasonable time.
Luckily there is a very simple way of getting it down to $O(n^2)$.
Along with computing the 3-way split, we also compute the ideal 2-way split as if we only had low and mid parts available.
Those can then be used by later cells, only splitting into two again, between the precalculated ideal 2-way and the high part.
This way each part only compares at most $n$ options, $n$ times.
This results in a runtime of $O(n^2)$ which in practice executes in ms for $n = 500$ and very reasonable time for large n.

#### BFS leaf solver

At the end of each recursive call of splitting chunks there needs to be a criterion when to stop.
The naive approach is to stop once there is only one element, since that is naturally sorted.
A little more interesting is to stop at 2 elements and swap them if necessary.
The same idea we can take further, by increasing the amount of elements and storing how to ideally solve them to the top of A.
For this I have implemented a Breadth First Search (BFS) algorithm, exploring every possible permutation of k elements at all 4 locations and finding the fastest way to our goal (sorted at the top of A)
Because every operation has an operation that exactly undoes it, the cost from the goal to any state is the same as from the state to the goal.
This means we can start at the goal and try all 11 ops, storing what state we've reached with which cost.
After that we can start at each of those states and see where we end up trying all the 11 ops.
If it is a new state we store it with cost 2.
If its a state we already reached (by nature with lower or equivalent cost) we ignore it.
We keep going with this approach until we have found every permutation of `K_LEAF` leaves.

#### Optimizing low disorder and small n

One very simple trick we implemented was to run the simple algorithm after completing the run.
If the simple algorithm results in lower numbers we take those.
We still are within $O(n \log n)$ because we take a minimum of two things, one of them is always in $O(n \log n)$.
This 2nd run pays off for very small n (up to around 12) and for almost sorted lists.
Because the simple algorithm has a real runtime complexity (not the way its understood in this project) of $O(n^3)$ we only use it for n up to 1000 to avoid slowing down the complex algorithm.

#### Complexity

**Ops per layer:** On every layer of splitting every element is moved one with a max of 3 ops.
This is at most $3n$ ops per layer.

**Number of layers:** Since the DP is a minimization of ops and equal thirds is one of the options, getting to the leaves can never be worse than if we chose equal thirds.
Even with equal thirds there would only be $O(\log n)$ layers with a constant for the leaves.

This gives $O(n \log n)$ ops even before taking advantage of leaf-solving, DP or any merge-passes we do later.
All of them are guaranteed to only produce improvements.

**Real time complexity:**
Although the subject only concerns itself with "time complexity" understood as asymptotic complexity of operations in relationship to n, for practical reasons actual time complexity is a factor.

1. The part dominating the rest is the DP table generation.
   It creates a table of size n at 4 locations.
   For every one of those cells it tries up to n splits two times.
   This falls into $O(n^2)$ and thereby dominates the rest.
2. The recursive splitting handles n elements per layer and splits $O(\log n)$ times.
   That's $O(n \log n)$.
3. The leaf solver is the same size irrespective of n, giving us $O(1)$.
4. The merge-pass at the end is linear per op so $O(\text{ops})$.
   We have $O(n \log n)$ ops so it takes $O(n \log n)$.
5. Trying out the simple algo takes $O(n^3)$ but only up to $n = 1000$.
   This means we can bound it by a constant.

So overall we have a real time complexity of $O(n^2)$ with an op complexity of $O(n \log n)$.

**Real space complexity:**
Space complexity is dominated by the ops list with $O(n \log n)$ space requirements.
Every other part is linear or below.

#### Concrete upper bound for $n = 500$

We can do better than just an asymptotic upper bound if we look at $n = 500$ specifically.
Here is a simple proof that the number of operations will always be below 5500 for $n = 500$ and the program configured with `K_LEAF = 7`:

1. **Splitting:** The pivoting plan only depends on n, not the permutation of ranks.
   For a fixed n of 500 the split results in 78 leaves and costs exactly 2666 (for every split level we calculate part size $\cdot$ route length for every split).
2. **Solving the leaves:** Each of the 78 leaves have at most 7 elements.
   From the BFS distance table we can read that there is no permutation of 7 elements on any location that takes more than 20 steps to solve onto the top of A.
   Therefore, solving the leaves can at most take $78 \cdot 20$ steps.
3. **Total:** This results in $2666 + 78 \cdot 20 = 4226$ operations as an upper bound for $n = 500$ . $\square$

Later optimizations only improve the total.

Tighter bounds (including < 4000) can be proven with a bit more effort but because 4226 is already far below 5500 I will leave it at that.

Note that this proof does only apply to the complex algorithm.
Should the adaptive version choose the medium or even simple algorithm, the bound doesn't apply.

### Adaptive strategy

**Idea:** Measure how sorted the input already is and pick the strategy that fits that amount of disorder.
Without a flag, `--adaptive` is used.

**Disorder:** The disorder is the fraction of inverted pairs, meaning pairs where a bigger number appears before a smaller one, out of all $\frac{n(n-1)}{2}$ pairs.
It is measured once, before any operation is made.
For `4 67 3 87 23` there are 4 inverted pairs out of 10, so the disorder is 40%.
Counting the pairs takes $O(n^2)$ time and $O(1)$ extra space, and no operations.
Internally it is stored in hundredths of a percent, so 20% is 2000.

**Thresholds:** The thresholds of 20% and 50% and the complexity target of each regime are given by the subject, so we did not tune them.
We only chose which algorithm serves each regime.

| Disorder          | Strategy                    | Operations     | Space (ops list) |
|-------------------|-----------------------------|----------------|------------------|
| below 20%         | Simple (greedy insertion)   | $O(n^2)$       | $O(n^2)$         |
| 20% to below 50%  | Medium (K-sort)             | $O(n \sqrt n)$ | $O(n \sqrt n)$   |
| 50% and above     | Complex (3-way quick sort)  | $O(n \log n)$  | $O(n \log n)$    |

**Techniques per regime:**
- **Below 20%:** Greedy insertion.
  It always inserts the cheapest element, so it gets cheaper the less the input has to be moved.
  The complex strategy would waste operations here, because its pivot plan depends only on n and ignores the existing order.
- **20% to below 50%:** K-sort.
  For $n < 40$ it hands over to greedy insertion, which is constant work for a bounded n and does not change the bound.
- **50% and above:** The complex strategy, where the cost of the DP and the BFS leaf solver pays off.
  For $n \le 1000$ it also runs greedy insertion afterwards and keeps the shorter result (see above).
- **All regimes:** The merge pass runs over the final operation list.

**Complexity:** In every regime the chosen strategy meets the target of that regime, because the selection itself makes no operations.
Besides the ops list, every strategy only needs the two stacks, which is $O(n)$.
The complex strategy additionally keeps the DP table, which is also $O(n)$.
The merge pass allocates buffers of the size of the ops list, so it does not change the order of the space.
The flags `--simple`, `--medium` and `--complex` skip the selection and force a strategy.

### General merge pass optimization

Irrespective of the algorithm chosen, before we print the operations we run a simple merge-pass over the ops to avoid unnecessary ops and join two stack ops together.
The idea is simple: We split the ops into two lists depending on where they have an effect.
`rr`, `rrr` and `ss` get split into the respective one stack ops.
`pa` and `pb` both change both stacks depending on the state of the other.
We treat them as walls.
Between those we only care about the order of the ops on the stack, not what happens on the other.
This makes it possible to rearrange them in a way we can join them with ops on the other stack of the same kind.

For example:

```text
rb sb ra sb ra sa
```

would become:

```text
A: ra ra sa
B: rb sb sb
```

Here we first cancel opposites, meaning `sb sb` gets deleted.
Then we can merge `ra` and `rb` to `rr`.
In the end we have `rr ra sa`, three less then before.

### Benchmark mode

`--bench` prints a report to `stderr` after the operations are printed to `stdout`

Example (`./push_swap --bench --simple 4 67 3 87 23`):

```text
[bench] disorder: 40.00%
[bench] strategy: Simple / O(n²)
[bench] total_ops: 9
[bench] sa:  1  sb:  0  ss:  0  pa:  2  pb:  2
[bench] ra:  0  rb:  0  rr:  0  rra:  4  rrb:  0  rrr:  0
```

**How it works:**
- The total is the length of the recorded operation list.
- The per-operation counts come from one pass over that list, with a count array indexed by the operation enum.
  The counts sum to the total.
- Disorder is stored as hundredths of a percent and printed with two decimals.
- The strategy line shows the chosen strategy and its complexity class.
  In Adaptive mode it shows the strategy the selector picked.
- Output goes through `printferr`, our own formatter which is a truncated [ft_printf](https://github.com/paulischmauli/ft_printf) with fd set to 2.

## Results

**Setup:**
Every row uses random permutations of n distinct integers, and every output was verified with the checker.
Counts are operations after the merge pass, shown as average with (min–max).

### Random input

| n     | Trials | `--simple`              | `--medium`              | `--complex`             |
|-------|-------:|-------------------------|-------------------------|-------------------------|
| 100   | 200    | 586 (524–654)           | 533 (491–571)           | **512** (488–533)       |
| 500   | 100    | 5397 (5097–5639)        | 4567 (4409–4796)        | **3536** (3494–3577)    |
| 1000  | 40     | 14373 (13786–14918)     | 12043 (11767–12340)     | **7957** (7897–8037)    |
| 2000  | 10     | 39102 (38523–39932)     | 32403 (32156–32741)     | **17712** (17678–17767) |

The subject asks for fewer than 700 operations for $n = 100$ and fewer than 5500 for $n = 500$ to count as excellent.
All three strategies stay below 700 at $n = 100$ in every run.
At $n = 500$ `--medium` (worst 4796) and `--complex` (worst 3577) stay below 5500 in every run, while `--simple` only does so on average (worst 5639).

### Very small n

For $n \le 6$ every permutation was run, for larger n 300 random permutations.
The cells show the average with the worst run in brackets.

| n  | Inputs | `--simple`    | `--complex`   |
|---:|-------:|--------------:|--------------:|
| 1  | 1      | 0.00 (0)      | 0.00 (0)      |
| 2  | 2      | 0.50 (1)      | 0.50 (1)      |
| 3  | 6      | 1.17 (2)      | 1.17 (2)      |
| 4  | 24     | 5.83 (8)      | 5.21 (8)      |
| 5  | 120    | 7.28 (10)     | 7.00 (10)     |
| 6  | 720    | 10.31 (13)    | 10.03 (13)    |
| 7  | 300    | 13.50 (17)    | 12.93 (16)    |
| 8  | 300    | 16.70 (21)    | 16.28 (20)    |
| 9  | 300    | 20.22 (25)    | 19.48 (25)    |
| 10 | 300    | 23.47 (28)    | 22.80 (28)    |
| 11 | 300    | 27.34 (32)    | 26.73 (32)    |
| 12 | 300    | 31.08 (39)    | 30.64 (36)    |

`--medium` is identical to `--simple` here, because it hands over to greedy insertion below $n = 40$.

### Different amounts of disorder

| Disorder | `--simple` | `--medium` | `--complex` | `--adaptive` |
|---------:|-----------:|-----------:|------------:|-------------:|
|       0% | 0          | 0          | 0           | 0            |
|       1% | 1665       | **1556**   | 1665        | 1665         |
|       5% | 2070       | **1948**   | 2070        | 2070         |
|      10% | **2428**   | 2630       | **2428**    | 2428         |
|      20% | 3338       | 3368       | **3308**    | 3368         |
|      30% | 4059       | 3950       | **3548**    | 3950         |
|      50% | 5409       | 4550       | **3544**    | 3544         |
|      70% | 3965       | 5142       | **3550**    | 3550         |
|      80% | 3250       | 5369       | **3248**    | 3248         |
|      90% | **2583**   | 5603       | **2583**    | 2583         |
|     100% | **1494**   | 5166       | **1494**    | 1494         |


# Instructions

### Requirements

- `cc`
- `make`

### Compilation

From the repository root run:

```sh
make        # builds libft, then the push_swap executable
make clean  # removes object files
make fclean # removes object files and the executable
make re     # fclean followed by all
make bonus  # builds the checker executable
```

### Usage

```sh
./push_swap [strategy] [--bench] <numbers...>
```

Numbers can be given as separate arguments or as a quoted string with spaces in between the numbers.
The program then prints the operations, one per line, to `stdout`.
Nothing is printed for an empty input or a already sorted one.
In benchmark mode the report gets printed to `stderr`.

| Flag         | Strategy                                           |
|--------------|----------------------------------------------------|
| `--simple`   | Greedy insertion, O(n²)                            |
| `--medium`   | K-Sort, O(n√n)                                     |
| `--complex`  | Quicksort with DP-chosen pivots, O(n log n)        |
| `--adaptive` | Chooses a strategy from the input's disorder       |
| *(none)*     | Same as `--adaptive`                               |
| `--bench`    | Prints a report to `stderr` after the operations   |

In adaptive mode, input with less then 20% uses Simple, input below 50% uses Medium and anything above uses Complex.
Invalid Inputs prints `Error` followed by a newline.
Invalid inputs include non-numeric inputs, duplicates and values outside the `int` range.

### Bonus: checker

The `checker` verifies that a list of operations actually sorts a stack.
Build it with `make bonus`.

```sh
./checker <numbers...>
```

The stack is given the same way as for `push_swap`: as separate arguments or as a quoted string, with the first number on top of stack A.
`checker` then reads operations from `stdin`, one per line, each ending with a newline, until the input ends or an empty line is read.
Nothing is printed if no arguments are given.

After reading, the operations are executed on the stack:
- `OK` is printed to `stdout` if A is sorted in ascending order and B is empty.
- `KO` is printed to `stdout` in every other case.
- `Error` is printed to `stderr` and the exit code is 1 if an argument is invalid (same rules as for `push_swap`), or if a line is not one of the 11 operations (unknown, wrong case, extra characters or missing newline).

The strategy flags of `push_swap` are not accepted by `checker`.

Example:

```text
$ ./checker 3 2 1 0
rra
pb
sa
rra
pa
OK
$ ./checker 3 2 1 0
sa
rra
pb
KO
$ ./checker 3 2 one 0
Error
```

To check `push_swap` directly:

```sh
ARG="4 67 3 87 23"; ./push_swap $ARG | ./checker $ARG
```

# Resources

The Algorithms and Data-structures class at TU informed most of the decision making and algorithm design.
Having a wide set of tools to try out was immensely helpful, especially considering the weird constraints of this project.

We also brainstormed with many students on campus, finding clever approaches to make things work within the norm.

Testing was done by hand, testing each others code, by a tester (https://github.com/ahmadkailany/Push_Swap_Tester) and many possible combinations of flags and inputs where run through valgrind and funcheck. Running those test was sometimes offloaded to AI for quicker iteration.

## Contributions
### spuschma (Simon)
- General structure
- Ring-Buffer Stacks
- Part of the parsing
- Complex Algorithm
- Medium Algorithm
- Merge-pass optimization
- Bonus
- Makefiles

### paziehen (Paul)
- Disorder calculation
- Adaptive selection
- Simple Algorithm
- Benchmark
- `printferr` - small printf-style function, that writes to fd2

## AI
AI was used heavily for trying out promising paths and optimizations in a lab on Simon's server before deciding for the algorithms.
The complex algorithm was developed by Simon utilizing everything they've learned from studying Computer Science, especially the course on Algorithms and Data-structures.

AI was also used for testing, so we don't have to constantly switch branches, compare, leak check and so on.

The following parts of this README were written by AI:
- Adaptive strategy
- Bonus Checker
- Results tables

