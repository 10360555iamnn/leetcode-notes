// ===== Hierholzer 一筆畫 =====
class Solution {
public:
    unordered_map<int, vector<int>> adj;    // 每個點出去的箭頭
    vector<int> path;                       // 卡住的順序
    void dfs(int x) {
        while (!adj[x].empty()) {           // 還有箭頭沒走
            int y = adj[x].back();
            adj[x].pop_back();              // 走過就拆掉
            dfs(y);
        }
        path.push_back(x);                  // 卡住了才記下來
    }
    vector<vector<int>> validArrangement(vector<vector<int>>& pairs) {
        unordered_map<int, int> deg;        // 出度 - 入度
        for (auto& p : pairs) {
            adj[p[0]].push_back(p[1]);
            deg[p[0]]++; deg[p[1]]--;
        }
        int start = pairs[0][0];
        for (auto& [x, d] : deg) if (d == 1) start = x;
        dfs(start);
        reverse(path.begin(), path.end());  // 倒過來才是路線
        vector<vector<int>> ans;
        for (int i = 0; i + 1 < path.size(); i++)
            ans.push_back({path[i], path[i + 1]});
        return ans;
    }
};
