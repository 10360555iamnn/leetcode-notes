// ===== 雙指針 O(n) =====
class Solution {
public:
    int firstMatchingIndex(string s) {
        int n = s.size();
        for (int i = 0, j = n - 1; i <= j; i++, j--)   // 兩個指標往中間走
            if (s[i] == s[j]) return i;                 // 一樣就回傳左邊
        return -1;                                      // 都沒有
    }
};
