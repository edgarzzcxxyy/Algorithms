# BFS / Grid / Graph (and trees)

| # | Mistake | Wrong | Right | Times | Where |
|---|---------|-------|-------|-------|-------|
| 1 | Rows vs columns | `for (j = 0; j < grid.size(); j++)` (in both scans) | rows `grid.size()`, columns `grid[0].size()` | 3 | 2026-12 Q2 [994](../graphs/0994_rotting_oranges.cpp) |
| 2 | Copy-paste slip: used the other variable | `new_c = curr_r + dc`; right child handled with `node.left` | `new_c = curr_c + dc`; `node.right` | 2 | 2026-12 Q2 994; 2026-11 [314](../trees/0314_vertical_order.py) |
| 3 | Didn't mark the cell when pushing it, so it got pushed again and again | `grid[r][c] == 2;` | mark (`= 2` / add to visited) at the moment you push | 1 | 2026-12 Q2 994 |
| 4 | Level loop: level size taken wrong | `item < grid[0].size()` (column count); `item <= queue.size()` (re-read every iteration while pushing, plus one extra) | `int sz = q.size(); for (int k = 0; k < sz; k++)` | 2 | 2026-12 Q2 994 |
| 5 | Counted pops instead of minutes | `step++` after every pop | `step++` once per level | 1 | 2026-12 Q2 994 |
| 6 | Minutes off by one: the last round infects nobody but still counts | `return step;` | `return max(0, step - 1);`, or count `fresh` and loop `while (!q.empty() && fresh > 0)` | 1 | 2026-12 Q2 994 |
| 7 | Started from one source; multi-source only after being asked | — | push **every** source before the BFS loop | 1 | 2026-12 Q2 994 |
| 8 | Built an undirected graph one way | `graph[a].append(b)` only | `graph[a].append(b); graph[b].append(a)` | 1 | 2026-11 [gas station](../graphs/gas_station_shortest_path.py) |
| 9 | Visited on the node only when the state has more (fuel) | `visited = {city}` | `visited = {(city, fuel)}`, same tuple in the queue | 1 | 2026-11 gas station |
| 10 | One shared variable for something each queue entry owns | one `fuel` for the whole BFS | `city, fuel = queue.popleft()` | 1 | 2026-11 gas station |
| 11 | Target check nested inside another check | `if city in stations: ... if city == end` | check `city == end` right after popping | 1 | 2026-11 gas station |
| 12 | Unreachable returned 0 | `return 0` | `return -1` | 1 | 2026-11 gas station |
| 13 | DFS for "top to bottom" order in a tree | DFS | BFS keeps top-to-bottom order | 1 | 2026-11 314 |
| 14 | min/max column initialized to ±inf | `minCol = inf` | start at 0 (the root's column) | 1 | 2026-11 314 |
