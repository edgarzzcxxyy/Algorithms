# Sliding Window

| # | Mistake | Wrong | Right | Times | Where |
|---|---------|-------|-------|-------|-------|
| 1 | Shrink rule: first jumped left to right, then moved left only once | on a repeat: `left = right` → then "left + 1 once" | `while (s[right] is in the window) { remove s[left]; left++; }` | 2 | 2026-12 Q3 [3](../sliding-window/0003_longest_substring_without_repeating.cpp) |
| 2 | Never added `s[right]` to the set | no `insert` | `check.insert(in[right]);` after shrinking | 1 | 2026-12 Q3 3 |
| 3 | `right` started at 1, so index 0 was skipped and `"a"` returned 0 | `int right = 1;` | `int right = 0;` | 1 | 2026-12 Q3 3 |
| 4 | Sliding window on a sum problem with negative numbers | grow while `cur < k` | prefix sum + hash map ([560](../prefix-sum/0560_subarray_sum_equals_k.py)); a window only works when all numbers are non-negative | 1 | 2026-11 560 |

Counterexamples that caught the shrink-rule bugs: `"dvdf"` → 3, `"abcbd"` → 3.
