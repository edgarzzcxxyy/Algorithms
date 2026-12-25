/*
LeetCode 994. Rotting Oranges
(mock interview 2026-12, Q2: "infected servers in a data center grid")
Category: Graphs
Core algorithm: multi-source BFS level by level from every infected cell; then scan for any healthy cell left

0 = empty, 1 = healthy, 2 = infected. Each minute, infected cells infect healthy neighbors (up/down/left/right).
Return the minutes until no healthy cell is left, or -1 if some can never be reached.
The last BFS round infects no one, so the number of rounds is minutes + 1 → return step - 1 (0 if no rounds).
Time O(m * n), Space O(m * n).

My code from the mock, final version (my comments kept).
Mistakes made along the way: ../mistakes/
*/
#include <bits/stdc++.h>
using namespace std;

int steptoInfect(vector<vector<int>>& grid){
    int step = 0;
    queue<pair<int, int>> queue;
    vector<vector<int>> move = {{0,1}, {1,0}, {-1, 0}, {0,-1}};

    for (int i = 0; i < grid.size(); i++){
        for(int j = 0; j < grid[0].size(); j++){
            if(grid[i][j] == 2){ queue.push({i,j});}
        }
    }

    while (!queue.empty()){
        int queueLength = queue.size();
        for(int item = 0; item < queueLength; item++){
            pair<int, int> coordinate = queue.front();
            queue.pop();
            int curr_r = coordinate.first, curr_c = coordinate.second;
            for(int i = 0; i < 4; i++){
                int new_r = curr_r + move[i][0];
                int new_c = curr_c + move[i][1];
                if (0 <= new_r && new_r < grid.size() && 0 <= new_c && new_c < grid[0].size() && grid[new_r][new_c] == 1 ){
                // if (0 <=new_r < grid.size() && 0 <= new_c < grid[0].size() && grid[new_r][new_c] == 1){
                    grid[new_r][new_c] = 2;
                    // grid[new_r][new_c] == 2;
                    queue.push({new_r, new_c});
                }

            }
        }
        step++;
    }

    for (int i = 0; i < grid.size(); i++){
        for (int j = 0; j < grid[0].size(); j++){
            if(grid[i][j] == 1){ return -1;}
        }
    }
    return step > 0 ? step - 1:0;
    //return step == 1 ? step - 1:0; 如果step 等于1 的话 return step -1 等于0 如果step 不等于1的return 0 => 怎么都等于0
}

int main(){
    vector<pair<vector<vector<int>>, int>> cases = {
        {{{2,1,1},{1,1,0},{0,1,1}}, 4},     // example
        {{{2,1,1}}, 2},                     // one row
        {{{2,1,1},{0,1,1},{1,0,1}}, -1},    // unreachable
        {{{2}}, 0},                         // no healthy cell
        {{{0}}, 0},                         // empty slots only
        {{{1}}, -1},                        // no infected cell
        {{{2,1},{1,2}}, 1},                 // two sources
        {{{2},{1},{1},{1}}, 3},             // one column
    };
    for (auto& [grid, want] : cases) assert(steptoInfect(grid) == want);
    cout << "ok" << endl;
}
