// ===== 做法一：統計每個節點度數 O(n) =====
class Solution {
public:
    int findCenter(vector<vector<int>>& edges) {
        int n = edges.size() + 1;
        vector<int> deg(n + 1, 0);
        for (const auto& e : edges) {
            deg[e[0]]++;
            deg[e[1]]++;
        }
        for (int i = 1; i <= n; ++i) {
            if (deg[i] == n - 1) return i;
        }
        return -1;
    }
};

// ===== 做法二：只看前兩條邊找共同端點 O(1) =====
class Solution {
public:
    int findCenter(vector<vector<int>>& edges) {
        int u = edges[0][0], v = edges[0][1];
        int x = edges[1][0], y = edges[1][1];
        if (u == x || u == y) {
            return u;
        }
        return v;
    }
};
