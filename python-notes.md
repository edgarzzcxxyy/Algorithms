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

na, b = heapq.heappop(heap)          # unpack in the same order you pushed
a = -na                              # undo the negation: a=3, b=1
```

If two keys can tie and the items can't be compared (dicts, custom objects), add a counter as a tiebreaker so Python never compares the items themselves:

```python
for i, item in enumerate(items):
    heapq.heappush(h, (item["score"], i, item))
```

Putting a dict into a heap: `.items()` only splits it into key and value; the order still comes from the tuple's first element.

```python
d = {"a": 3, "b": 1, "c": 2}
h = []
for k, v in d.items():
    heapq.heappush(h, (v, k))        # smallest value on top
v, k = heapq.heappop(h)              # v=1, k='b'
```

### Or define `__lt__` on a class

Use it when the conditions get complex or you don't want negation. `__lt__` returning True means **self is closer to the top** (not reversed, unlike a C++ priority_queue comparator):

```python
class Item:
    def __init__(self, a, b):
        self.a, self.b = a, b
    def __lt__(self, other):          # heapq only uses <
        if self.b != other.b:
            return self.b > other.b   # larger b on top
        return self.a < other.a       # b tie: smaller a on top

h = [Item(a, b) for a, b in [[3, 1], [1, 5], [1, 2], [2, 9]]]
heapq.heapify(h)
x = heapq.heappop(h)                  # x.a=2, x.b=9
```

| | Python | C++ (see [cpp-notes.md](cpp-notes.md)) |
|---|--------|-----|
| Simple cases | sort key first in a tuple, negate for descending | `greater<>` or a comparator |
| Complex conditions | class with `__lt__` | struct with `operator()` |
| Direction | `__lt__` True = closer to the top | comparator true = x is weaker, goes back |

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

## How `key=` works

`sorted` calls the `key` function **once per element**, sorts by the returned values, then outputs the original elements in that order. It compares the returned values, not the elements.

`key=lambda kv: (kv[1][1], kv[0])` is the same as:

```python
def get_key(kv):
    return (kv[1][1], kv[0])    # returns a tuple: (second number, key)
```

With `d = {"c": [9, 1], "a": [3, 1], "b": [1, 5]}`:

| Element `kv` | `get_key(kv)` returns |
|--------------|-----------------------|
| `('c', [9, 1])` | `(1, 'c')` |
| `('a', [3, 1])` | `(1, 'a')` |
| `('b', [1, 5])` | `(5, 'b')` |

Sorting the right column: `(1, 'a') < (1, 'c') < (5, 'b')`, so the output is a, c, b (still the original elements).

A **tuple** is a group of values in parentheses, like `(1, 'c')`; `t[0]` is `1`. It's like a list but can't be changed after creation. Tuples (and lists) compare element by element: first element first, the next only on a tie.

**One value vs a tuple:** the difference is what happens on a tie.

```python
key=lambda kv: kv[1][1]             # returns 1, 1, 5: one condition; a tie keeps the original order → c, a, b
key=lambda kv: (kv[1][1], kv[0])    # returns (1,'c'), (1,'a'), (5,'b'): a tie moves on to the key → a, c, b
```

C++ is different: there's no precomputed list of keys. Its comparator gets two original elements on every comparison (about n log n calls vs n calls of `key` in Python). See [cpp-notes.md](cpp-notes.md).

## Sorting a HashMap (dict)

A dict keeps insertion order (Python 3.7+), but it is not sorted. Sort its keys or items into a list.

`d.items()` gives every `(key, value)` pair as a tuple; `d.keys()` gives only keys, `d.values()` only values. `for k, v in d.items()` unpacks each tuple into two variables. (Looping `for k in d` gives keys only.) `items()` is a view, not a list: it follows changes to the dict; use `list(d.items())` for a list.

```python
d = {"b": 2, "a": 3, "c": 2}

sorted(d)                                        # keys: ['a', 'b', 'c']
sorted(d.items())                                # by key: [('a', 3), ('b', 2), ('c', 2)]
sorted(d.items(), key=lambda kv: kv[1])          # by value ascending
sorted(d.items(), key=lambda kv: kv[1], reverse=True)   # by value descending
sorted(d.items(), key=lambda kv: (-kv[1], kv[0]))       # value desc, then key asc
dict(sorted(d.items(), key=lambda kv: kv[1]))    # back to a dict in that order
sorted(d, key=d.get)                             # only the keys, ordered by value
```

By key vs by value: `sorted(d.items())` sorts by key because a tuple compares its first element first (or write `key=lambda kv: kv[0]`); `key=lambda kv: kv[1]` sorts by value.

### One format for everything: put the sort field first

Unpack with `for k, v in d.items()` and build tuples with **whatever you sort by in front**:

```python
d = {"b": 2, "a": 3, "c": 1}

sorted((k, v) for k, v in d.items())    # by key:   [('a', 3), ('b', 2), ('c', 1)]
sorted((v, k) for k, v in d.items())    # by value: [(1, 'c'), (2, 'b'), (3, 'a')]
sorted((-v, k) for k, v in d.items())   # value descending, ties by key ascending

for v, k in sorted((v, k) for k, v in d.items()):   # unpack in the tuple's order
    print(k, v)
```

| Order wanted | Tuple |
|--------------|-------|
| by key | `(k, v)` |
| by value | `(v, k)` |
| value descending | `(-v, k)` |
| value descending, then key descending | `(v, k)` with `reverse=True` |

`reverse=True` flips every field at once. To flip only one numeric field, negate it. This is the same trick as heapq (`(-a, b)`), so sorting and priority queues share one pattern.

### When the value is a list

```python
d = {"a": [3, 1], "b": [1, 5, 2], "c": [1, 2]}
```

| Sort by | Code | Order |
|---------|------|-------|
| the whole list (element by element) | `sorted((v, k) for k, v in d.items())` | c, b, a |
| one element, e.g. `v[1]` | `sorted((v[1], k) for k, v in d.items())` | a, c, b |
| list length | `sorted((len(v), k) for k, v in d.items())` | a, c, b |
| list sum | `sorted((sum(v), k) for k, v in d.items())` | c, a, b |
| `v[0]` descending, then `v[1]` ascending | `sorted((-v[0], v[1], k) for k, v in d.items())` | a, c, b |

- Lists compare like tuples: `[1, 2] < [1, 5, 2]` because 2 < 5 at index 1.
- Adding `k` breaks ties by key.
- The lists must hold comparable values (mixing numbers and strings raises `TypeError`); `v[1]` raises `IndexError` if a list is shorter than 2.

Comparing **only** the second number, with `d = {"c": [9, 1], "a": [3, 1], "b": [1, 5]}`:

| Need | Code | Order |
|------|------|-------|
| second number, then key on a tie | `sorted((v[1], k) for k, v in d.items())` | a, c, b |
| only the second number, ties keep the original order | `sorted(d.items(), key=lambda kv: kv[1][1])` | c, a, b |
| second number descending | `sorted(d.items(), key=lambda kv: -kv[1][1])` | b, c, a |

`kv[1]` is the value (the list), `kv[1][1]` its second number.

Sorting each list inside the dict is a different task: `{k: sorted(v) for k, v in d.items()}`.

Counting, then most frequent first:

```python
from collections import Counter
cnt = Counter("abracadabra")
cnt.most_common(2)              # [('a', 5), ('b', 2)]
heapq.nlargest(2, cnt, key=cnt.get)   # top 2 keys by count, O(n log k)
```

Sorting is O(n log n); `nlargest` / `most_common(k)` are O(n log k).
