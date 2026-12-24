// ===== 做法一：暴力模擬每一輪 O(n log n)（TLE） =====
class Solution {
public:
    int bulbSwitch(int n) {
        vector<bool> on(n + 1, false);
        for (int i = 1; i <= n; i++) {
            for (int j = i; j <= n; j += i)
                on[j] = !on[j];
        }
        int ans = 0;
        for (int i = 1; i <= n; i++) ans += on[i];
        return ans;
    }
};

// ===== 做法二：安全整數開根號 O(1) =====
class Solution {
public:
    int bulbSwitch(int n) {
        int r = sqrt(n);                        // 浮點開根號取初值
        while (1LL * (r + 1) * (r + 1) <= n)    // 防偏小，轉 long long 防溢位
            r++;
        while (1LL * r * r > n)                 // 防偏大
            r--;
        return r;
    }
};
