# lab8 — `lin.cpp`


## Problem (informal)

Bajtazar runs the Bajtocian Railway Lines (BKL). Companies submit `n` cargo
**requests**, each described by a triple `(a, b, t)` with `a < b`:

- `[a, b]` — the closed segment of the railway used by this request,
- `t` — the time (a natural number) at which the cargo is to be sent.

A constant `k` is given that says how close in time two requests must be in
order to interfere with each other. Two requests `(a₁, b₁, t₁)` and
`(a₂, b₂, t₂)` **collide** iff

1. their segments overlap, i.e. `[a₁, b₁] ∩ [a₂, b₂] ≠ ∅`, **and**
2. their times are close, i.e. `|t₁ − t₂| ≤ k`.

The task is to count the number of colliding **pairs** of requests.

Constraints: `1 ≤ n ≤ 2·10⁵`, `1 ≤ k ≤ 10⁹`, `1 ≤ aᵢ, bᵢ, tᵢ ≤ 10⁹`. Duplicate
requests are allowed.

## Idea

The two collision conditions live on different axes, so they are handled by
two different structures, combined into one pass:

- **Segment overlap on the X axis** is detected with a classical **sweep
  line**. Each request contributes two events — `OPEN` at `a` and `CLOSE` at
  `b` — sorted by position. While sweeping, the multiset of currently open
  requests is exactly the set of segments that contain the current X
  coordinate, so any two of them overlap.
- **Time-distance filter** is handled with a **segment tree keyed by
  compressed time**. When a request is closed, we ask the tree how many of
  the currently open requests have a time within `[t − k, t + k]`. Each such
  open request is one whose segment overlaps the closing segment **and** whose
  time is within `k`, i.e. exactly a collision partner.

Counting at `CLOSE` events ensures every pair is counted **exactly once**:
the pair is registered the moment its right-most-closing endpoint is reached.

## Walkthrough of the implementation

1. **Read input** and create two events per request — `OPEN` (`isEnd = false`)
   at `a` and `CLOSE` (`isEnd = true`) at `b`. Each event also carries the
   request's `t` and a unique `eventId`.

2. **Coordinate-compress the times.** All distinct values of `t` go into
   `sortedTimes`; `timeMapping` maps a raw `t` to its compressed index. This
   bounds the segment-tree size by the number of distinct times (`≤ n`),
   independent of the `10⁹` upper bound on `t`.

3. **Pre-compute, for each compressed time, the bounds of its time window.**
   For each compressed index `i` (with raw value `t = sortedTimes[i]`) we
   store
   - `minTime[i]` — the smallest existing time `≥ t − k`,
   - `maxTime[i]` — the largest existing time `≤ t + k`.

   This turns the time-window check into a single range query
   `[minTime, maxTime]` on the compressed axis. The lookups are done with
   `std::set::lower_bound`.

4. **Sort events by position.** Ties at the same `position` are broken so that
   `OPEN` precedes `CLOSE` (segments sharing a single endpoint count as
   overlapping, per the problem's `[a, b]` closed-interval semantics);
   `eventId` is used as a final stable tiebreaker.

5. **Sweep.** Walk through the events in sorted order:
   - on an `OPEN` event, increment the segment tree at this request's
     compressed time;
   - on a `CLOSE` event, **first remove** this request from the tree, **then**
     range-query the tree on `[minTime, maxTime]` to count how many other
     currently open requests have a compatible time. Add that count to the
     running answer.

   Removing the closing request before querying is what avoids self-counting.

6. The segment tree is a standard non-recursive, power-of-two-padded sum tree
   (`initializeSegmentTree`, `updateSegmentTree`, `queryTree`); `base` is the
   smallest power of two `≥ timesCount`, and updates / queries walk the tree
   in `O(log T)`.

## Complexity

Let `T` be the number of distinct time values (`T ≤ n`).

- Sorting events: `O(n log n)`.
- Sweep: each of the `2n` events does `O(log T)` work in the tree —
  `O(n log T)` total.
- Time-window precomputation: `O(T log T)` using `std::set::lower_bound`.

Overall: **`O(n log n)`** time, **`O(n)`** memory — well inside the limits for
`n ≤ 2·10⁵`. The intermediate counts of overlapping pairs can reach
`Θ(n²)` in the worst case, so the running total is accumulated in a 64-bit
integer (`long`/`long int`).
