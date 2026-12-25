# Sorting and Comparators

See also [../cpp-notes.md](../cpp-notes.md) and [../python-notes.md](../python-notes.md).

| # | Mistake | Wrong | Right | Times | Where |
|---|---------|-------|-------|-------|-------|
| 1 | Tie-break in the wrong direction (wanted alphabetical) | `return a.first > b.first;` | `return a.first < b.first;` | 1 | 2026-12 Q1 [692](../hash-map/0692_top_k_frequent_words.cpp) |
| 2 | Asked about ties only after starting to code | — | ask "how are ties ranked?" during clarification | 1 | 2026-12 Q1 692 |

## Easy to confuse

| Topic | Rule |
|-------|------|
| `sort` comparator | `comp(a, b)` true → a goes **in front**. `<` ascending, `>` descending |
| `priority_queue` comparator | `comp(x, y)` true → x is **weaker**, goes back. `less` (default) → largest on top; `greater` → smallest on top |
| Same comparator, sort vs pq | the **last** element of the `sort` result is the pq's `top()` |
| Python `__lt__` for heapq | True → self is closer to the top (not reversed, unlike C++) |
| Python `key=` | called once per element; returns the value to compare (a tuple for several conditions) |
| C++ `sort` vs `stable_sort` | `sort` doesn't keep the original order of ties; `stable_sort` does (Python `sorted` always does) |
| Several conditions in C++ | `if (a.x != b.x) return a.x < b.x; return a.y < b.y;` or `tie(a.x, a.y) < tie(b.x, b.y)` |
