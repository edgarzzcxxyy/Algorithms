# Hash Map / Set

| # | Mistake | Wrong | Right | Times | Where |
|---|---------|-------|-------|-------|-------|
| 1 | Count starts at 0 on the first occurrence, so every count is 1 short | `if (found) m[t]++; else m[t] = 0;` | `m[t]++;` (a missing key starts at 0, then +1). Python: `Counter(...)` or `d[t] = d.get(t, 0) + 1` | 1 | 2026-12 Q1 [692](../hash-map/0692_top_k_frequent_words.cpp) |
| 2 | Sorting an `unordered_map` directly (its iterators can't be sorted) | `sort(m.begin(), m.end(), ...)` | `vector<pair<K, V>> v(m.begin(), m.end()); sort(v.begin(), v.end(), ...);` | 1 | 2026-12 Q1 692 |
| 3 | Removed from the set but never added to it, so the set stayed empty | only `check.erase(...)` | `check.insert(in[right]);` after shrinking | 1 | 2026-12 Q3 [3](../sliding-window/0003_longest_substring_without_repeating.cpp) |
| 4 | Poor variable name for the counter (also an interviewer note in 2026-11) | `test` | `freq`, `count` | 1 | 2026-12 Q1 692 |
