// ===== 做法一：每一格都試（TLE） =====
class Solution {
public:
    bool canMakeSubsequence(string s, string t) {   // 每一格都試著換掉，O(n·m)，會超時，僅供理解
        int n = s.size(), m = t.size();
        for (int i = 0; i < n; i++) {                // 換掉第 i 格：它變成萬用字，配什麼都可以
            int j = 0;                               // t 的下一個可用位置
            for (int k = 0; k < n && j <= m; k++, j++) {
                if (k == i) continue;                // 萬用字直接用掉 t[j]
                while (j < m && t[j] != s[k]) j++;   // 找下一個一樣的字母
            }
            if (j <= m) return true;                 // 整個 s 都配進 t 裡
        }
        return false;
    }
};

// ===== 做法二：左右貪心 + suf =====
class Solution {
public:
    bool canMakeSubsequence(string s, string t) {
        int n = s.size(), m = t.size();
        vector<int> suf(n + 1, m);                   // suf[i]：s[i..] 從 t 尾巴往前配，最晚從哪開始
        for (int i = n - 1; i >= 0; i--) {
            int j = suf[i + 1] - 1;
            while (j >= 0 && t[j] != s[i]) j--;
            suf[i] = j;                              // 找不到就是負的
        }
        int p = 0;                                   // 左邊配完後，t 的下一個可用位置
        for (int i = 0; i < n; i++) {
            if (p < suf[i + 1]) return true;         // 中間空出一格給 s[i]
            while (p < m && t[p] != s[i]) p++;
            if (p == m) return false;                // 左邊放不進去
            p++;
        }
        return true;                                 // s 本來就是子序列
    }
};
