// ===== 做法一：每一格都往下檢查（可能 TLE） =====
class Solution {
public:
    int countPyramids(vector<vector<int>>& grid) {
        int m = grid.size(), n = grid[0].size(), ans = 0;
        for (int dir : {1, -1})                              // 1：正的金字塔，-1：倒的金字塔
            for (int i = 0; i < m; i++)
                for (int j = 0; j < n; j++) {                // 每一格都當頂點
                    if (grid[i][j] == 0) continue;
                    for (int k = 1; ; k++) {                 // 一排一排往下檢查
                        int r = i + dir * k, left = j - k, right = j + k;
                        if (r < 0 || r >= m || left < 0 || right >= n) break;   // 超出土地
                        bool ok = true;
                        for (int c = left; c <= right && ok; c++)
                            if (grid[r][c] == 0) ok = false;
                        if (!ok) break;                      // 遇到貧瘠就停
                        ans++;                               // 整排都肥沃，多一座
                    }
                }
        return ans;
    }
};

// ===== 做法二：動態規劃 O(m·n) =====
class Solution {
public:
    int countDown(vector<vector<int>> h) {           // 傳值：複製一份，不會改到原本的土地
        int m = h.size(), n = h[0].size(), ans = 0;
        for (int i = m - 2; i >= 0; i--) {           // 從倒數第二排往上
            for (int j = 1; j < n - 1; j++) {
                if (h[i][j] == 0) continue;
                int low = min({h[i + 1][j - 1], h[i + 1][j], h[i + 1][j + 1]});
                h[i][j] = low + 1;                   // 以這格為頂點，最高幾層
                ans += low;                          // 高度減一 = 幾座金字塔
            }
        }
        return ans;
    }
    int countPyramids(vector<vector<int>>& grid) {
        int ans = countDown(grid);                   // 正的金字塔
        reverse(grid.begin(), grid.end());           // 上下翻轉
        return ans + countDown(grid);                // 倒的金字塔
    }
};
