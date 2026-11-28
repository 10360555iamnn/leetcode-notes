// ===== 0/1 背包 + 剩下買最便宜的 =====
class Solution {
public:
    int maximumSaleItems(vector<vector<int>>& items, int budget) {
        int n = items.size(), cheap = INT_MAX;
        vector<int> dp(budget + 1, 0);  // dp[b]：花不超過 b 元，「第一件」最多換到幾件
        for (int i = 0; i < n; i++) {
            int f = items[i][0], p = items[i][1];
            int val = 1;                                    // 買到的那一件
            for (int j = 0; j < n; j++)
                if (j != i && items[j][0] % f == 0) val++;  // 送的
            cheap = min(cheap, p);
            for (int b = budget; b >= p; b--)               // 從大到小：每種只啟動一次
                dp[b] = max(dp[b], dp[b - p] + val);
        }
        int ans = 0;
        for (int b = 0; b <= budget; b++)                   // 剩下的錢全買最便宜的
            ans = max(ans, dp[b] + (budget - b) / cheap);
        return ans;
    }
};
