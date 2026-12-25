# Edge Cases

## Checklist

- **Size:** empty input; one element (`"a"`, `[[2]]`); one row or one column
- **k:** `k = 0`; `k` larger than the number of distinct items
- **Impossible:** no start / source; something unreachable; return value for it (usually -1)
- **Ties:** equal frequency or equal key; which goes first
- **Values:** negatives; zero (and 0 as a falsy value in Python); duplicates; any character, not just letters
- **Leftovers:** final carry; last round of a loop doing nothing

## Misses

| # | Case missed | What happened | Times | Where |
|---|-------------|---------------|-------|-------|
| 1 | `k = 0` | pushed before checking `size() == k`, returned every word | 1 | 2026-12 Q1 [692](../hash-map/0692_top_k_frequent_words.cpp) |
| 2 | One element | `"a"` returned 0 (`right` started at 1) | 1 | 2026-12 Q3 [3](../sliding-window/0003_longest_substring_without_repeating.cpp) |
| 3 | One row | `[[2,1,1]]` crashed (chained comparison) and only column 0 was scanned | 1 | 2026-12 Q2 [994](../graphs/0994_rotting_oranges.cpp) |
| 4 | Nothing to do | `[[2]]` returned 1 instead of 0; `[[0]]` returned -1 | 1 | 2026-12 Q2 994 |
| 5 | Nothing possible | `min([])` crashed instead of returning -1 | 1 | 2026-11 [322](../dynamic-programming/0322_coin_change.py) |
| 6 | Tiny input base case | `len(nums) <= 1 → return 1`; one element counts only if it equals k | 1 | 2026-11 [560](../prefix-sum/0560_subarray_sum_equals_k.py) |
| 7 | 0 is falsy in Python | `if not beginCity` returned early for city 0 | 1 | 2026-11 [gas station](../graphs/gas_station_shortest_path.py) |
| 8 | Final carry | carry left over after both strings end | 1 | 2026-11 [415](../two-pointers/0415_add_strings.py) |
| 9 | Zero weight | weight 0 with k == n loops forever | 1 | 2026-11 [K Winners](../prefix-sum/kwinners.py) |
