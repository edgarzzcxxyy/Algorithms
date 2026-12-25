# Two Pointers

| # | Mistake | Wrong | Right | Times | Where |
|---|---------|-------|-------|-------|-------|
| 1 | Converted 0-based indices to 1-based the wrong way | `push_back(left)`, `push_back(right -1)` | `push_back(left + 1)`, `push_back(right + 1)` | 1 | 2026-12-25, [167](../two-pointers/0167_two_sum_ii.cpp) Two Sum II |

## 167 Two Sum II: returned indices

| Version | Time | Changed | Result |
|---------|------|---------|--------|
| v1 | 2026-12-25 22:04 | first version | 5 of 5 test cases wrong: returned indices; no `return` after the loop |
| v2 | 2026-12-25 22:07 | `left` → `left + 1`, `right -1` → `right + 1`, added `return {};` | all correct |

### v1

Pointer movement is right, only the returned indices are wrong:

```cpp
//优化概念解析一个操作拿到了n个数据
#include <vector>
using namespace std;

vector<int> TwoSum(vector<int> & nums, int target){
    int left = 0, right = nums.size() - 1;
    vector<int> res;
    while(left < right){
        if(nums[left]+nums[right] == target){
            res.push_back(left);
            res.push_back(right -1);
            return res;
        }
        else if(nums[left]+nums[right] > target){
            right--;
        }
        else{
            left++;
        }
    }
}
```

**What happened:** `numbers = [2,7,11,15]`, `target = 9` should return `[1,2]`; this returns `[0,0]`.

**Why:** the problem counts from 1, `left` and `right` count from 0. Every 0-based index becomes 1-based by adding 1, for both pointers.

Also in this code: no `return` after the loop, see [C++ syntax #12](cpp-syntax.md).

### v1 → v2

```diff
-            res.push_back(left);
-            res.push_back(right -1);
+            res.push_back(left + 1); //one index 
+            res.push_back(right + 1);
             return res;
...
     }
+    return {};
 }
```

Full v2: [0167_two_sum_ii.cpp](../two-pointers/0167_two_sum_ii.cpp)
