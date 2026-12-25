/*
LeetCode 692. Top K Frequent Words
(mock interview 2026-12, Q1: "return the k most frequently searched queries")
Category: Hash Map
Core algorithm: count with unordered_map, copy into a vector, sort by (freq desc, word asc), take the first k

Ties: the word that comes first alphabetically ranks higher. Output from most to least frequent.
Time O(n + m log m), Space O(m); n = total queries, m = distinct queries.

My code from the mock, final version (my comments kept).
Mistakes made along the way: ../mistakes/
*/
#include <bits/stdc++.h>
using namespace std;

vector<string> topKQueries(vector<string>& queries, int k){
    unordered_map<string, int> test; //count
    vector<string> res;
    for (auto& term: queries){
        // if(test.find(term) != test.end()){
        //     test[term]++;
        // }
        // else{
        //     test[term] = 0;
        // }
        test[term]++;
        //注意freq 初始值是如果不declre的话 但是已经出现一次了
    }
    vector<pair<string, int>> for_sort(test.begin(), test.end());

    sort(for_sort.begin(), for_sort.end(), [](const auto& a, const auto & b){
        if (a.second != b.second){return a.second > b.second;}
        return a.first < b.first;
        //字母顺序小的在前面的话要小于
    });

    for(const auto& [term, freq]: for_sort){
        // res.push_back(term);
        if(res.size() == k){
            return res;
        }
        res.push_back(term);
        //Handle Case if k == 0 or we can have return res if k == 0 at the beginning
    }
    return res;
}

int main(){
    vector<string> q = {"apple", "banana", "apple", "cherry", "banana", "apple"};
    vector<string> tie = {"banana", "apple", "banana", "apple", "cherry"};
    vector<string> empty = {};
    assert((topKQueries(q, 2) == vector<string>{"apple", "banana"}));
    assert((topKQueries(tie, 1) == vector<string>{"apple"}));         // tie → alphabetical
    assert((topKQueries(q, 0) == vector<string>{}));                  // k = 0
    assert((topKQueries(q, 3) == vector<string>{"apple", "banana", "cherry"}));
    assert((topKQueries(q, 5) == vector<string>{"apple", "banana", "cherry"}));  // k > distinct
    assert((topKQueries(empty, 2) == vector<string>{}));
    cout << "ok" << endl;
}
