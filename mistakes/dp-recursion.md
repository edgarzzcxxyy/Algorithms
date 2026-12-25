# DP / Recursion

| # | Mistake | Wrong | Right | Times | Where |
|---|---------|-------|-------|-------|-------|
| 1 | No "impossible" path: `min()` of an empty list raises `ValueError` | `return min(res)` when no coin fits | track `best = inf`, return `-1` if it stays `inf` | 1 | 2026-11 [322](../dynamic-programming/0322_coin_change.py) |
| 2 | Plain DFS without memo: exponential (amount 25 → 30 was ~8x slower) | `dfs(remaining - c, coinNum + 1)` | memoize on `remaining`, or bottom-up DP | 1 | 2026-11 322 |
| 3 | Passing a running total down blocks memoization | `dfs(remaining, coinNum)` | `dfs(remaining)` returns "fewest coins for remaining" | 1 | 2026-11 322 |
