# Mistake Collection

Every mistake I've actually made in practice and mock interviews, grouped by module. Each entry has the wrong code, the right code, how many times it happened, and where.

Review a module's file before practicing that module. Before saying "done" on a problem, run the checklist below.

## Modules

| Module | File | Entries |
|--------|------|---------|
| C++ syntax | [cpp-syntax.md](cpp-syntax.md) | 12 + how to read error messages |
| Python syntax | [python-syntax.md](python-syntax.md) | 10 |
| Hash map / set | [hash-map-set.md](hash-map-set.md) | 4 |
| Sorting and comparators | [sorting-comparators.md](sorting-comparators.md) | 2 + things easy to confuse |
| BFS / grid / graph | [bfs-grid-graph.md](bfs-grid-graph.md) | 14 |
| Two pointers | [two-pointers.md](two-pointers.md) | 1 |
| Sliding window | [sliding-window.md](sliding-window.md) | 4 |
| DP / recursion | [dp-recursion.md](dp-recursion.md) | 3 |
| Edge cases | [edge-cases.md](edge-cases.md) | checklist + 9 misses |
| Interview process | [interview-process.md](interview-process.md) | 8 |

## Repeated most often

| Mistake | Times | Module |
|---------|-------|--------|
| Rows vs columns: used `grid.size()` where `grid[0].size()` was needed | 3 | [BFS / grid](bfs-grid-graph.md) |
| Didn't test with the actual code (traced the intended algorithm, or didn't trace) | 3 | [Interview process](interview-process.md) |
| BFS level loop: level size taken wrong | 2 | [BFS / grid](bfs-grid-graph.md) |
| `? :` written backwards | 2 | [C++ syntax](cpp-syntax.md) |
| `0 <= x < n` chained comparison in C++ | 2 | [C++ syntax](cpp-syntax.md) |
| Missing semicolon | 2 | [C++ syntax](cpp-syntax.md) |
| `List[int]` type without importing it | 2 | [Python syntax](python-syntax.md) |
| Skipped or late clarification | 2 | [Interview process](interview-process.md) |
| Copy-paste slip: used the other variable (`curr_r` for the column, `node.left` for the right child) | 2 | [BFS / grid](bfs-grid-graph.md) |

## Checklist before saying "done"

1. Trace **my code, line by line**, on 2–3 tiny inputs: one element, all the same (`"bbbbb"`), one row or one column.
2. Check the edge cases in [edge-cases.md](edge-cases.md): empty, k = 0, nothing reachable, ties.
3. C++: every statement ends with `;`, each `(` / `{` is closed, `=` vs `==`, no `0 <= x < n`.
4. Grid: rows `grid.size()`, columns `grid[0].size()`; row index with row variable, column with column variable.
5. Say the time and space complexity, and what each variable in it means.

## Adding a mistake

- **Same mistake again:** add 1 to Times and add the new place to Where.
- **Keep the original code:** store the code exactly as I wrote it, together with the error message. Don't replace it with a summary or file it under a more general mistake.
- **Record every version with git:** each version I write is its own commit on the solution file, titled `<number> v<n>: what changed`, with the result and the reason in the message. The mistake file keeps a version table linking to the commits.
- **New mistake:** add a row to the module's table: what went wrong, wrong code, right code, Times = 1, Where (date + problem).
- Update **Repeated most often** when something reaches 2.
