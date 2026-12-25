# Python Syntax

See also [../python-notes.md](../python-notes.md).

| # | Mistake | Wrong | Right | Times | Where |
|---|---------|-------|-------|-------|-------|
| 1 | `List` used as a type without importing it | `defaultdict(List[int])`, `coins: List[int]` | `defaultdict(list)`, `coins: list[int]` (or `from typing import List`) | 2 | 2026-11 [314](../trees/0314_vertical_order.py), [322](../dynamic-programming/0322_coin_change.py) |
| 2 | Square brackets for a call | `res.append[...]` | `res.append(...)` | 1 | 2026-11 314 |
| 3 | Assigning an outer variable inside a nested function | `minColumn = ...` inside `dfs` | `nonlocal minColumn` first | 1 | 2026-11 314 |
| 4 | `if` without `else` overwrites the value; a negative index silently reads from the end | `if ptr < 0: digit = 0` then `digit = int(s[ptr])` | `digit = int(s[ptr]) if ptr >= 0 else 0` | 1 | 2026-11 [415](../two-pointers/0415_add_strings.py) |
| 5 | Instance method called on the class: the first argument becomes `self` | `Solution.coinExchange([1,2,5], 11)` → `TypeError: missing ... 'amount'` | `Solution().coinChange([1,2,5], 11)` or a top-level function | 1 | 2026-11 322 |
| 6 | Forgot `print`: the run shows nothing | `coinExchange([1,2,5], 11)` | `print(coinExchange([1,2,5], 11))` | 1 | 2026-11 322 |
| 7 | `append` with two arguments instead of a tuple | `queue.append(city, fuel - 1)` | `queue.append((city, fuel - 1))` | 1 | 2026-11 [gas station](../graphs/gas_station_shortest_path.py) |
| 8 | `set()` takes one iterable | `visited = set(fuel, city)` | `visited = {(begin, c)}` | 1 | 2026-11 gas station |
| 9 | Wrong type-hint syntax | `list(list(int))` | `list[list[int]]` | 1 | 2026-11 gas station |
| 10 | Typos in names | `remainning`, `defualtdict`, `gasStaion`, `fule` | spell-check names before running | 4 typos | 2026-11 322, gas station |
