// ===== 試每個起點 + 查表 =====
class Solution {
public:
    bool matchReplacement(string s, string sub, vector<vector<char>>& mappings) {
        bool can[128][128] = {};                     // can[old][new]：可以換就是 true
        for (auto& p : mappings) can[p[0]][p[1]] = true;
        int n = s.size(), m = sub.size();
        for (int i = 0; i + m <= n; i++) {           // sub 對齊到 s 的第 i 格
            int j = 0;
            while (j < m && (sub[j] == s[i + j] || can[sub[j]][s[i + j]])) j++;
            if (j == m) return true;                 // 每一格都對上
        }
        return false;
    }
};
