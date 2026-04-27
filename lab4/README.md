# lab4 — `moz.cpp`


## Problem (informal)

Given an integer `k` and a sequence of `n` queries `q_1, …, q_n`, for each query
`q_i` we must compute the number of length-`q_i` paths of a 1-D random walk that
stays inside the strip `[0, k]` (i.e. starts at `0`, takes `q_i` steps of size `±1`,
and at every prefix the position remains in `[0, k]`). Each answer is reported
modulo `10^9`.

## Idea

Let `dp[t][j]` be the number of valid walks of length `t` that end at position `j`.
The recurrence is the classic reflected random walk:

```
dp[t+1][j] = dp[t][j-1] + dp[t][j+1]      with the boundary 0 ≤ j ≤ k
```

The answer for a query of length `q` is `Σ_j dp[q][j]`.

A naive evaluation would recompute the table for every query. Two observations
make the solution efficient:

1. **Sort queries by length.** If the queries are processed in non-decreasing
   order of `q`, we only need to advance the DP forward — never restart it.
2. **Keep just one row.** Only the current row `dp[t][·]` is needed to compute
   the next one, so memory is `O(k)`.

After answering, results are reordered back to the original input order before
printing.

## Walkthrough of the implementation

- `struct query { number, q, result }` keeps the original index so the output
  can be restored after sorting.
- Queries are read, then sorted by `q` ascending.
- `dp` is initialised to the row for `t = 0`: a single walk of length 0 ends at
  every position (the code stores `1` for all `j` because the problem counts
  every starting cell as a valid empty walk; this matches the recurrence used).
- A pointer `row` tracks which DP row is currently materialised. For each
  sorted query we advance `row` up to `query.q` by repeatedly applying the
  recurrence, taking everything modulo `10^9`.
- Once `row == query.q`, the answer is `Σ dp[j] mod 10^9`.
- Finally queries are sorted back by original index and printed space-separated.

## Complexity

Let `Q = max query length`. The DP is advanced at most `Q` times, each step
costs `O(k)`, so the total work is `O(Q · k + n log n)` — the `n log n` comes
from sorting the queries. Memory is `O(k + n)`.
