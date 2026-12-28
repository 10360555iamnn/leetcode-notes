// ===== 狀態壓縮 DP + 位元直跳 O(n · 2^n) =====
class Solution {
public:
    int maxProfit(int n, vector<vector<int>>& edges, vector<int>& score) {
        if (edges.empty()) {
            sort(score.begin(), score.end());
            int ans = 0;
            for (int i = 0; i < n; ++i) ans += (i + 1) * score[i];
            return ans;
        }
        int pre[22] = {};
        for (const auto& e : edges) pre[e[1]] |= 1 << e[0];
        static int dp[1 << 22];
        int full = 1 << n, all = full - 1;
        memset(dp, -1, full * sizeof(int));
        dp[0] = 0;
        for (int mask = 0; mask < all; ++mask) {
            int cur = dp[mask];
            if (cur < 0) continue;
            int pos = __builtin_popcount(mask) + 1;
            int rem = all ^ mask;
            while (rem) {
                int bit = rem & -rem;
                int i = __builtin_ctz(rem);
                rem ^= bit;
                if ((mask & pre[i]) == pre[i]) {
                    int nxt = mask | bit;
                    dp[nxt] = max(dp[nxt], cur + pos * score[i]);
                }
            }
        }
        return dp[all];
    }
};
