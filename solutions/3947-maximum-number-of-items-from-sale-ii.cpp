// ===== 貪心 + 走倍數 O(n log n) =====
class Solution {
public:
    int maximumSaleItems(vector<vector<int>>& items, int budget) {
        int n = items.size();
        vector<int> freq(n + 1, 0), mult(n + 1, 0);
        for (auto& it : items) freq[it[0]]++;               // 每個因子出現幾次
        for (int f = 1; f <= n; f++)                        // 只走 f 的倍數
            for (int m = f; m <= n; m += f) mult[f] += freq[m];
        long long cheap = LLONG_MAX;
        vector<pair<long long, int>> deals;                 // (價格, 買一送一名額)
        for (auto& it : items) {
            cheap = min(cheap, (long long)it[1]);
            deals.push_back({it[1], mult[it[0]] - 1});      // 扣掉自己
        }
        sort(deals.begin(), deals.end());                  // 便宜的先
        long long left = budget, ans = 0;
        for (auto [p, c] : deals) {
            if (p > 2 * cheap) break;                      // 不如買兩件最便宜的
            long long t = min((long long)c, left / p);
            ans += 2 * t;
            left -= t * p;
            if (t < c) break;                              // 錢不夠買下一個名額
        }
        ans += left / cheap;                               // 剩下的錢買最便宜的
        return ans;
    }
};
