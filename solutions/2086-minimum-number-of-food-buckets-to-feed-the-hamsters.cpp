// ===== 貪心：優先放右邊 =====
class Solution {
public:
    int minimumBuckets(string hamsters) {
        string& h = hamsters;                       // 取個短名字
        int n = h.size(), ans = 0;
        for (int i = 0; i < n; i++) {
            if (h[i] != 'H') continue;              // 不是倉鼠，跳過
            if (i > 0 && h[i - 1] == 'B') continue; // 左邊已經有桶子
            if (i + 1 < n && h[i + 1] == '.') {     // 優先放右邊
                h[i + 1] = 'B'; ans++;
            } else if (i > 0 && h[i - 1] == '.') {  // 右邊不行才放左邊
                h[i - 1] = 'B'; ans++;
            } else return -1;                       // 兩邊都不能放
        }
        return ans;
    }
};
