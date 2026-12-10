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

The comparator works **the opposite way from `sort`**: returning true means `a` has **lower** priority and goes after `b`. So `>` puts the smallest on top.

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
