// ===== 做法一：假裝答應再檢查 =====
class Solution {
    vector<vector<int>> g;                                // g[x]：x 的朋友
    vector<int> circle;                                   // 每個人屬於第幾圈
    void dfs(int x, int id) {                             // 沿著朋友關係，把同一圈標成同一個編號
        circle[x] = id;
        for (int y : g[x]) if (circle[y] == -1) dfs(y, id);
    }
public:
    vector<bool> friendRequests(int n, vector<vector<int>>& restrictions,
                                vector<vector<int>>& requests) {
        g.assign(n, {});
        vector<bool> result;
        for (auto& r : requests) {
            g[r[0]].push_back(r[1]);                      // ① 假裝答應
            g[r[1]].push_back(r[0]);
            circle.assign(n, -1);                         // 從頭找一遍所有的朋友圈
            for (int i = 0; i < n; i++) if (circle[i] == -1) dfs(i, i);
            bool ok = true;
            for (auto& x : restrictions)                  // ② 檢查每條限制：兩人同一圈了嗎？
                if (circle[x[0]] == circle[x[1]]) { ok = false; break; }
            if (!ok) {                                    // ③ 有違反：撤銷
                g[r[0]].pop_back();
                g[r[1]].pop_back();
            }
            result.push_back(ok);
        }
        return result;
    }
};

// ===== 做法二：並查集 =====
class Solution {
public:
    vector<int> parent;                                   // 每個人的上司
    int find(int x) {                                     // 找老大
        if (parent[x] != x) parent[x] = find(parent[x]);  // 路徑壓縮
        return parent[x];
    }
    vector<bool> friendRequests(int n, vector<vector<int>>& restrictions,
                                vector<vector<int>>& requests) {
        parent.resize(n);
        for (int i = 0; i < n; i++) parent[i] = i;        // 一開始自己是老大
        vector<bool> result;
        for (auto& r : requests) {
            int a = find(r[0]), b = find(r[1]);           // 兩邊的老大
            bool ok = true;
            for (auto& x : restrictions) {
                int p = find(x[0]), q = find(x[1]);
                if ((p == a && q == b) || (p == b && q == a)) {
                    ok = false; break;                    // 跨兩圈 → 衝突
                }
            }
            if (ok) parent[a] = b;                        // 合併兩圈
            result.push_back(ok);
        }
        return result;
    }
};
