# Hash Map

**Core idea:** count or look things up in O(1) by key; when the answer needs an order, copy the map into a vector / list and sort it.

**When to use:** frequencies, "top k by count", grouping by a key, "have I seen this before".

| # | Problem | Core algorithm | Time | Space |
|---|---------|----------------|------|-------|
| 692 | [Top K Frequent Words](0692_top_k_frequent_words.cpp) (C++) | Count with `unordered_map`, sort by (freq desc, word asc), take k | O(n + m log m) | O(m) |

n = total items, m = distinct items.

## Mistakes

In the mistake collection: [hash map / set](../mistakes/hash-map-set.md), [sorting and comparators](../mistakes/sorting-comparators.md), [C++ syntax](../mistakes/cpp-syntax.md).
