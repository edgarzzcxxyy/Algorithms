/*
LeetCode 167. Two Sum II - Input Array Is Sorted
(灵神 基础算法精讲, lesson 1, in-class problem)
Category: Two Pointers
Core algorithm: two pointers from both ends of a sorted array; sum too big → right--, too small → left++

Return the two positions, counted from 1. Exactly one solution is guaranteed.
Time O(n), Space O(1) besides the answer.

My code, final version (my comments kept).
Mistakes made along the way: ../mistakes/two-pointers.md
*/
//优化概念解析一个操作拿到了n个数据
#include <vector>
using namespace std;

vector<int> TwoSum(vector<int> & nums, int target){
    int left = 0, right = nums.size() - 1;
    vector<int> res;
    while(left < right){
        if(nums[left]+nums[right] == target){
            res.push_back(left + 1); //one index 
            res.push_back(right + 1);
            return res;
        }
        else if(nums[left]+nums[right] > target){
            right--;
        }
        else{
            left++;
        }
    }
    return {};
}

// tests
#include <cassert>
#include <iostream>
int main(){
    vector<int> a = {2, 7, 11, 15}, b = {2, 3, 4}, c = {-1, 0}, d = {3, 3}, e = {-5, -2, 0, 4, 9};
    assert((TwoSum(a, 9) == vector<int>{1, 2}));
    assert((TwoSum(b, 6) == vector<int>{1, 3}));
    assert((TwoSum(c, -1) == vector<int>{1, 2}));   // two elements, negative
    assert((TwoSum(d, 6) == vector<int>{1, 2}));    // equal values
    assert((TwoSum(e, 7) == vector<int>{2, 5}));
    assert(TwoSum(a, 100).empty());                 // no solution → {}
    cout << "ok" << endl;
}
