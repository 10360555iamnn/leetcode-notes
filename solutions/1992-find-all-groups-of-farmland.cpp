// ===== 做法一：把整組走一遍（BFS） =====
class Solution {
public:
    vector<vector<int>> findFarmland(vector<vector<int>>& land) {
        int m = land.size(), n = land[0].size();
        vector<vector<bool>> seen(m, vector<bool>(n, false));   // 記號：走過的格子
        vector<vector<int>> ans;
        int dr[4] = {1, -1, 0, 0}, dc[4] = {0, 0, 1, -1};
        for (int i = 0; i < m; i++)
            for (int j = 0; j < n; j++) {
                if (land[i][j] == 0 || seen[i][j]) continue;   // 森林、或已經算過的組
                int top = i, left = j, bottom = i, right = j;
                queue<pair<int, int>> q;                        // 把相連的農地全部走一遍
                q.push({i, j}); seen[i][j] = true;
                while (!q.empty()) {
                    auto [r, c] = q.front(); q.pop();
                    top = min(top, r); bottom = max(bottom, r); // 記下最上、最下、最左、最右
                    left = min(left, c); right = max(right, c);
                    for (int k = 0; k < 4; k++) {
                        int nr = r + dr[k], nc = c + dc[k];
                        if (nr < 0 || nr >= m || nc < 0 || nc >= n) continue;
                        if (land[nr][nc] == 1 && !seen[nr][nc]) { seen[nr][nc] = true; q.push({nr, nc}); }
                    }
                }
                ans.push_back({top, left, bottom, right});
            }
        return ans;
    }
};

// ===== 做法二：找左上角 O(1) 空間 =====
class Solution {
public:
    vector<vector<int>> findFarmland(vector<vector<int>>& land) {
        int m = land.size(), n = land[0].size();
        vector<vector<int>> ans;
        for (int i = 0; i < m; i++) {
            for (int j = 0; j < n; j++) {
                if (land[i][j] == 0) continue;                 // 森林
                if (i > 0 && land[i - 1][j] == 1) continue;    // 上面還是農地：不是左上角
                if (j > 0 && land[i][j - 1] == 1) continue;    // 左邊還是農地：不是左上角
                int r = i, c = j;
                while (r + 1 < m && land[r + 1][j] == 1) r++;  // 偷看下一格，往下走到底
                while (c + 1 < n && land[i][c + 1] == 1) c++;  // 往右走到底
                ans.push_back({i, j, r, c});
            }
        }
        return ans;
    }
};
