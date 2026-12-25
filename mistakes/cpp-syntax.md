# C++ Syntax

See also [../cpp-notes.md](../cpp-notes.md).

| # | Mistake | Wrong | Right | Times | Where |
|---|---------|-------|-------|-------|-------|
| 1 | Missing semicolon | `test[term]++` / `{return a.second > b.second}` | `test[term]++;` / `{return a.second > b.second;}` | 2 | 2026-12 Q1 [692](../hash-map/0692_top_k_frequent_words.cpp) |
| 2 | Lambda inside `sort`: extra `)`, missing `);` | `sort(b, e, [](const auto& a, const auto& b)){ ... }` | `sort(b, e, [](const auto& a, const auto& b){ ... });` | 1 | 2026-12 Q1 692 |
| 3 | `vector` has no `append` | `res.append(term);` | `res.push_back(term);` | 1 | 2026-12 Q1 692 |
| 4 | `==` where `=` was meant (compares, changes nothing) | `grid[r][c] == 2;` | `grid[r][c] = 2;` | 1 | 2026-12 Q2 [994](../graphs/0994_rotting_oranges.cpp) |
| 5 | Chained comparison: C++ computes `(0 <= x)` → 0 or 1, then compares that with `n`; out-of-range indices pass, and a 1-row grid even rejects row 0 → segfault | `0 <= new_r < grid.size()` | `new_r >= 0 && new_r < grid.size()` (Python allows the chain, C++ doesn't) | 2 (row and column) | 2026-12 Q2 994 |
| 6 | `cond ? a : b` backwards; read it as "condition ? value if true : value if false" | `step == 0 ? step - 1 : 0` (returns -1 or 0), then `step == 1 ? step - 1 : 0` (always 0) | `step > 0 ? step - 1 : 0`, or `max(0, step - 1)`, or a plain `if` | 2 | 2026-12 Q2 994 |
| 7 | Variable with the same name as its type | `queue<pair<int,int>> queue;` | `queue<pair<int,int>> q;` | 1 | 2026-12 Q2 994 |
| 8 | Didn't remember how to start the file | — | `#include <bits/stdc++.h>` + `using namespace std;` (GCC only; on Apple Clang include each header) | 1 | 2026-12 Q1 692 |
| 9 | Typo in a type name | `bvector<string>` | `vector<string>` | 1 | 2026-12 Q1 692 |
| 10 | `size()` (unsigned) compared with `int`: compiler warning only | `res.size() == k` | `(int)res.size() == k` | 1 | 2026-12 Q1 692 |
| 11 | Unfinished line at the top of the file; the editor puts the error on the **next** line (`应输入"{"`, C/C++ 130, on `vector`) | probably `namespace std` without `using` and `;` (the line itself wasn't visible, so not confirmed) | `using namespace std;` | 1 | 2026-12-25, 167 Two Sum II |

## Reading error messages

The reported line is where the compiler got stuck. The cause is often the line **above** it, so check upward first.

What g++ says when the top of the file is wrong and the next line is `vector<int> TwoSum(...)`:

| Top of the file | Error | Reported on |
|-----------------|-------|-------------|
| `namespace std` | `expected '{' before 'vector'` | the `vector` line |
| `namespace std;` | `expected '{' before ';' token` | the `namespace` line |
| `using namespace std` (no `;`) | `expected ';' before 'vector'` | the `using` line |
| `#include <vector>` missing | `'vector' does not name a type` | the `vector` line |

Correct start (works on a Mac, where Apple Clang has no `<bits/stdc++.h>`):

```cpp
#include <vector>
using namespace std;
```
