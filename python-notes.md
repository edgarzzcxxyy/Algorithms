# Python Notes for Algorithms

Python syntax and library usage that comes up in interview problems.

## Priority Queue (heapq) with custom order

`heapq` is a **min-heap** on a plain list. Lists and tuples compare element by element, so `[a, b]` is ordered by `a`, then by `b` on ties.

```python
import heapq

pairs = [[3, 1], [1, 5], [1, 2], [2, 9]]
heapq.heapify(pairs)        # in place, O(n)
heapq.heappop(pairs)        # [1, 2]: smallest a, then smallest b
pairs[0]                    # peek without popping
heapq.heappush(pairs, [0, 7])   # O(log n)
```

`heappush` / `heappop` have **no `key=` argument**. To order by something else, push a tuple whose first part is the sort key:

| Order wanted | Push |
|--------------|------|
| by `b` ascending | `(b, a)` |
| by `a` descending (max-heap) | `(-a, b)` |
| `a` ascending, then `b` descending | `(a, -b)` |
| by a computed key, keep the original item | `(key, item)` |

```python
heap = []
for a, b in [[3, 1], [1, 5], [2, 9]]:
    heapq.heappush(heap, (-a, b))    # largest a first
-heap[0][0]                          # 3
```

If two keys can tie and the items can't be compared (dicts, custom objects), add a counter as a tiebreaker: `(key, i, item)`.

Or define `__lt__` on a class:

```python
class Node:
    def __init__(self, a, b):
        self.a, self.b = a, b
    def __lt__(self, other):         # heapq only uses <
        return (self.a, -self.b) < (other.a, -other.b)
```

Top k without keeping a heap yourself: `heapq.nsmallest(k, data, key=...)`, `heapq.nlargest(k, data, key=...)`. These do take `key=`. O(n log k).

## Custom sort on lists of pairs

```python
pairs = [[3, 1], [1, 5], [1, 2]]
pairs.sort()                                   # by a, then b (in place)
sorted(pairs, key=lambda p: p[1])              # by b (new list)
sorted(pairs, key=lambda p: (p[0], -p[1]))     # a ascending, b descending
sorted(pairs, key=lambda p: p[0], reverse=True)
```

Sorting is stable: elements with equal keys keep their original order.

## Sorting a HashMap (dict)

A dict keeps insertion order (Python 3.7+), but it is not sorted. Sort its keys or items into a list:

```python
d = {"b": 2, "a": 3, "c": 2}

sorted(d)                                        # keys: ['a', 'b', 'c']
sorted(d.items())                                # by key: [('a', 3), ('b', 2), ('c', 2)]
sorted(d.items(), key=lambda kv: kv[1])          # by value ascending
sorted(d.items(), key=lambda kv: kv[1], reverse=True)   # by value descending
sorted(d.items(), key=lambda kv: (-kv[1], kv[0]))       # value desc, then key asc
dict(sorted(d.items(), key=lambda kv: kv[1]))    # back to a dict in that order
```

Counting, then most frequent first:

```python
from collections import Counter
cnt = Counter("abracadabra")
cnt.most_common(2)              # [('a', 5), ('b', 2)]
heapq.nlargest(2, cnt, key=cnt.get)   # top 2 keys by count, O(n log k)
```

Sorting is O(n log n); `nlargest` / `most_common(k)` are O(n log k).
