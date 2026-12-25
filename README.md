# Algorithms

Algorithm practice and mock interview solutions (Python and C++), grouped by core algorithm. Each topic folder's README has the core idea, a problem table and mistakes to remember. Each solution file starts with `Category:` and `Core algorithm:` lines.

## Topics

| Topic | Core idea | Problems |
|-------|-----------|----------|
| [Two Pointers](two-pointers/) | Two indices instead of nested loops; walk from the end for digit arithmetic | 167, 415, Two Sum (all pairs) |
| [Sliding Window](sliding-window/) | Grow right, shrink left while the window breaks the condition | 3 |
| [Hash Map](hash-map/) | Count / look up by key; sort the entries when order matters | 692 |
| [Prefix Sum](prefix-sum/) | Range sum = prefix difference; + hash map for target sums, + binary search for weighted pick | 560, K Winners |
| [Trees](trees/) | BFS / DFS carrying extra info (column, row) | 314, 987 |
| [Graphs](graphs/) | BFS for shortest path; expand the state when it depends on more than the node | 994, Shortest Trip with Fuel |
| [Dynamic Programming](dynamic-programming/) | Define `dp[x]`, write the transition, fill bottom-up or memoize | 322 |

## Mistake collection
- [mistakes/](mistakes/): every mistake I've made, by module (C++ syntax, Python syntax, hash map, sorting, BFS / grid, sliding window, DP, edge cases, interview process), with wrong vs right code, how many times, and where. Includes the checklist to run before saying "done".

## OOD
- [OOD](ood/): object-oriented design problems, kept separate because each combines several techniques (classes, hash maps, scans, rule methods). Files start with `Category: OOD` and `Core design:`. Locker, Parking Lot, Pizza Pricing

## Other
- [Python notes](python-notes.md): Python syntax for algorithms (heapq custom order, custom sort, sorting a dict)
- [C++ notes](cpp-notes.md): sorting a map with comparators, `tie`, `stable_sort`, priority_queue comparators, C++ vs Python
- [Mock interviews](mock-interviews/): session logs with problem lists, clarifications, interviewer notes, assessment
- [Behavioral](behavioral/): BQ notes and question list

## Adding a problem
1. Put the file in its topic folder as `NNNN_name.py` or `NNNN_name.cpp` (LeetCode number, if any).
2. Start the file with the title, `Category:` and `Core algorithm:`, then the approach and time/space complexity; add tests (`assert` under `if __name__ == "__main__"`, or in `main()` for C++).
3. Add a row to the topic README's table.
4. Add every mistake made on it to [mistakes/](mistakes/): bump Times if it's a repeat.
