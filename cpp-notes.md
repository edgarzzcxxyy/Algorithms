# C++ Notes for Algorithms

C++ syntax for sorting and priority queues, with the differences from Python. See [python-notes.md](python-notes.md) for the Python side.

## Sorting a map

`std::map` is already sorted by key; `unordered_map` has no order. To sort by anything else, copy it into a `vector<pair<K, V>>` and sort that:

```cpp
unordered_map<string, vector<int>> m = {{"c", {9, 1}}, {"a", {3, 1}}, {"b", {1, 5}}};
vector<pair<string, vector<int>>> v(m.begin(), m.end());
// a.first = key, a.second = value
```

### The comparator gets two elements

```cpp
sort(v.begin(), v.end(), [](const auto& a, const auto& b) {
    return /* should a come before b? */;
});
```

While sorting, `sort` keeps picking two elements and asking your function "should `a` come before `b`?". Which pairs it asks about is up to `sort`; the function just has to answer correctly for any two.

Example with `c: [9, 1]`, `a: [3, 1]`, `b: [1, 5]` and `return a.second[1] < b.second[1];`:

| a | b | computes | returns | meaning |
|---|---|----------|---------|---------|
| `('c', {9,1})` | `('b', {1,5})` | `1 < 5` | true | c before b |
| `('b', {1,5})` | `('a', {3,1})` | `5 < 1` | false | b not before a |
| `('c', {9,1})` | `('a', {3,1})` | `1 < 1` | false | c not before a (and a not before c → tie) |

### Common conditions

| Order wanted | `return` | Result |
|--------------|----------|--------|
| key ascending | `a.first < b.first` | a b c |
| key descending | `a.first > b.first` | c b a |
| value's second number | `a.second[1] < b.second[1]` | c / a tie: order not guaranteed with `sort` |
| second number, then key | `tie(a.second[1], a.first) < tie(b.second[1], b.first)` | a c b |

### Several conditions

Check them in order with `if`:

```cpp
sort(v.begin(), v.end(), [](const auto& a, const auto& b) {
    if (a.second[1] != b.second[1]) return a.second[1] < b.second[1];  // 1st condition
    return a.first < b.first;                                          // tie → 2nd condition
});
// a c b
```

Or in one line with `std::tie`, which packs values into a tuple; tuples compare the first element, then the next on a tie (same rule as Python tuples):

```cpp
return tie(a.second[1], a.first) < tie(b.second[1], b.first);
```

`tie` puts every field in the same direction. If one field should be descending, use the `if` form:

```cpp
if (a.second[1] != b.second[1]) return a.second[1] > b.second[1];  // second number descending
return a.first < b.first;                                          // tie → key ascending
// b a c
```

### Stable or not

`sort` is **not stable**: elements that tie can end up in either order. `stable_sort` (same call) keeps their original order, like Python's `sorted`.

```cpp
vector<pair<string, vector<int>>> v = {{"c", {9, 1}}, {"a", {3, 1}}, {"b", {1, 5}}};
stable_sort(v.begin(), v.end(), [](const auto& a, const auto& b) {
    return a.second[1] < b.second[1];
});
// c a b  (c and a tie, original order kept)
```

A vector copied from an `unordered_map` starts in no particular order, so "original order" only means something when the vector's order is known.

### Rules
- Use only `<` or `>` in a comparator, never `<=` / `>=`: comparing an element with itself must return false, otherwise it's undefined behavior.
- Take parameters as `const auto&` so vectors aren't copied on every comparison.
- `tie` is in `<tuple>` (included by `bits/stdc++.h`).

## Priority queue

```cpp
priority_queue<int> mx;                              // default: max-heap, top() is the largest
priority_queue<int, vector<int>, greater<int>> mn;   // greater: min-heap, top() is the smallest
```

### How to read the comparator: the weaker one goes back

`comp(x, y)` returning true means **x is weaker than y**. The weaker element goes back (further from the top, popped later); the strongest one is on top.

| Comparator | Definition | Who is weaker | Goes back | `top()` |
|------------|------------|---------------|-----------|---------|
| `less` (default) | `x < y` | the smaller one | small | the largest (max-heap) |
| `greater` | `x > y` | the larger one | large | the smallest (min-heap) |

`less` and `greater` are defined as `x < y` and `x > y`; the names don't flip. What feels flipped is the effect: `less` gives a max-heap, `greater` a min-heap.

Writing your own: the `return` condition says **when x is weaker**. To put the largest `b` on top, a smaller `b` is weaker, so write `return x.second < y.second;`. In short: in a priority_queue, write the opposite sign of what you want on top (`>` → smallest on top, `<` → largest on top).

Check: the element you want on top must give `comp(top, y) == false` for every other `y`. With `1, 5, 9`:

| Comparator | Candidate | `comp(candidate, others)` | On top? |
|------------|-----------|---------------------------|---------|
| `less` | 9 | `9 < 1` false, `9 < 5` false | yes |
| `less` | 5 | `5 < 9` true | no |
| `greater` | 1 | `1 > 5` false, `1 > 9` false | yes |
| `greater` | 9 | `9 > 1` true | no |

### Opposite of sort

`sort` uses the same comparator the other way: `comp(x, y)` true puts x **in front**. So `greater` in `sort` is descending, and in a priority_queue it's a min-heap.

| Comparator | `sort` | priority_queue |
|------------|--------|----------------|
| `less`, `x < y` | ascending: `[1, 5, 9]` | top is 9 |
| `greater`, `x > y` | descending: `[9, 5, 1]` | top is 1 |

Memory aid: with the same comparator, the **last** element of the `sort` result is the priority_queue's `top()`.

### A heap only guarantees the top

The priority_queue does not keep all elements sorted. Pushing `1..7` into `priority_queue<int>`:

```
internal order: 7 5 6 4 2 1 3   ← only the first is guaranteed to be the largest
pop order:      7 6 5 4 3 2 1   ← after each pop it re-adjusts, so the new top is the largest left
```

`top()` is O(1); `push` and `pop` are O(log n). Popping everything gives sorted order.

### Custom order on pairs `{a, b}`

Put what you sort by first in the pair. Remember the default is a **max-heap** (Python's heapq is a min-heap):

```cpp
vector<pair<int,int>> pairs = {{3, 1}, {1, 5}, {1, 2}, {2, 9}};   // {a, b}

priority_queue<pair<int,int>> h;                          // largest b on top
for (auto [a, b] : pairs) h.push({b, a});                 // top: b=9, a=2

priority_queue<pair<int,int>, vector<pair<int,int>>, greater<pair<int,int>>> h2;   // smallest b on top
for (auto [a, b] : pairs) h2.push({b, a});                // top: b=1, a=3

priority_queue<pair<int,int>> h3;                         // smallest b on top, via negation
for (auto [a, b] : pairs) h3.push({-b, a});               // top: -b=-1, a=3
```

| Top wanted | C++ | Python (heapq) |
|------------|-----|----------------|
| largest b | default heap, push `{b, a}` | push `(-b, a)` |
| smallest b | `greater<>`, push `{b, a}`; or default heap, push `{-b, a}` | push `(b, a)` |

### Custom comparator: use a struct

```cpp
struct Cmp {
    bool operator()(const pair<int,int>& a, const pair<int,int>& b) const {
        return a.second > b.second;    // smallest second on top
    }
};

priority_queue<pair<int,int>, vector<pair<int,int>>, Cmp> pq;
```

- `operator()` lets the struct be called like a function.
- Keep the `const` at the end; some compilers require it.
- Works in every C++ version, no extra arguments needed.
- The same struct can be passed to `sort` as `Cmp()`, but there `>` means descending. Keep separate comparators for `sort` and `priority_queue` to avoid mixing up the directions.

Several conditions: write "when is x weaker" for each condition in order.

```cpp
struct Cmp2 {
    bool operator()(const pair<int,int>& x, const pair<int,int>& y) const {
        // x = {a, b}
        if (x.second != y.second) return x.second < y.second;   // smaller b is weaker → largest b on top
        return x.first > y.first;                               // b tie: larger a is weaker → smallest a on top
    }
};

priority_queue<pair<int,int>, vector<pair<int,int>>, Cmp2> h(pairs.begin(), pairs.end());
// top: a=2, b=9
```

The same order in Python with `__lt__`, where the direction is **not** reversed (`__lt__` true = self is closer to the top):

```python
def __lt__(self, other):
    if self.b != other.b:
        return self.b > other.b     # larger b on top
    return self.a < other.a         # b tie: smaller a on top
```

| | Python `__lt__` | C++ struct |
|---|-----------------|------------|
| Returning true means | self is closer to the top | x is weaker, goes back |
| Largest b on top | `self.b > other.b` | `x.second < y.second` |

### With a lambda: decltype and pq(cmp)

```cpp
auto cmp = [](const pair<int,int>& a, const pair<int,int>& b) {
    return a.second > b.second;
};
priority_queue<pair<int,int>, vector<pair<int,int>>, decltype(cmp)> pq(cmp);
```

- The third template parameter must be a **type**. A lambda's type has no name you can write, so `decltype(cmp)` ("the type of `cmp`") fills it in.
- `sort` doesn't need this: it's a function, so the comparator's type is deduced from the argument.

Whether `pq(cmp)` can be shortened to `pq;`:

| Case | `pq;` allowed? |
|------|----------------|
| C++17 and earlier | No: compile error |
| C++20, lambda with empty `[]` | Yes |
| C++20, lambda that captures (e.g. `[&w]`) | No: compile error |
| struct comparator | Yes, any version |

The interview platform's C++ version isn't always 20, so with a lambda always write `pq(cmp)`, or just use a struct.

## C++ vs Python

| | Python | C++ |
|---|--------|-----|
| Function takes | 1 element: `kv` | 2 elements: `a, b` |
| Function returns | the value to compare (number or tuple) | `bool`: should `a` come before `b`? |
| How often it's called | once per element (n times): keys are computed first, then sorted | on every comparison (about n log n times) |
| Several conditions | return a tuple `(kv[1][1], kv[0])` | `if` in order, or `tie(...) < tie(...)` |
| Ties | always kept in original order (stable) | `sort` doesn't guarantee it; use `stable_sort` |
| Descending | `reverse=True` or negate | change `<` to `>` |
| Priority queue | `heapq` min-heap, put the sort key first in a tuple, e.g. `(-a, b)` | default max-heap; comparator is reversed (`>` = smallest on top) |
