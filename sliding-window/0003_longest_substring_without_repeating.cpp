/*
LeetCode 3. Longest Substring Without Repeating Characters
(mock interview 2026-12, Q3: "longest stretch of user actions with no repeat")
Category: Sliding Window
Core algorithm: sliding window + hash set; while s[right] is already in the window, remove s[left] and move left

Any character can appear (letters, digits, symbols, spaces; 'a' and 'A' differ). Return the length.
Time O(n): each character enters and leaves the set at most once. Space O(min(n, alphabet size)).

My code from the mock, final version.
Mistakes made along the way: ../mistakes/
*/
#include <bits/stdc++.h>
using namespace std;

int longestPath(string in){
    if(in.size() == 0){return 0;}

    unordered_set<char> check;

    int left = 0, right = 0, res = 0;

    while(right < in.size()){
        while(left < right && check.find(in[right]) != check.end()){
            check.erase(in[left]);
            left++;
        }
        check.insert(in[right]);
        res = max(res, right - left + 1);
        right += 1;
    }

    return res;
}

int main(){
    vector<pair<string, int>> cases = {
        {"abcabcbb", 3}, {"bbbbb", 1}, {"pwwkew", 3}, {"a", 1}, {"", 0},
        {"dvdf", 3}, {"abcbd", 3}, {"ab2", 3}, {"a1!a", 3}, {"aA", 2}, {"abba", 2}, {" ", 1},
    };
    for (auto& [s, want] : cases) assert(longestPath(s) == want);
    cout << "ok" << endl;
}
