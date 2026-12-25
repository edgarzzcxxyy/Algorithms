# Sliding Window

**Core idea:** keep a window `[left, right]` that always satisfies the condition. Move `right` forward one step at a time; while the window breaks the condition, move `left` forward (and remove what it passes).

**When to use:** longest / shortest contiguous substring or subarray with a property that only gets worse as the window grows (repeats, distinct count, sum of non-negative numbers). Not for sums with negative numbers: use [prefix sum](../prefix-sum/).

| # | Problem | Core algorithm | Time | Space |
|---|---------|----------------|------|-------|
| 3 | [Longest Substring Without Repeating Characters](0003_longest_substring_without_repeating.cpp) (C++) | Window + hash set; `while` the new char is in the set, remove `s[left]`, `left++` | O(n) | O(min(n, alphabet)) |

## Mistakes

In the mistake collection: [sliding window](../mistakes/sliding-window.md).
