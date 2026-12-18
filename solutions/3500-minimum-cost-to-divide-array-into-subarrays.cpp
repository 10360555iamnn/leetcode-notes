// ===== 做法一：多記段數 O(n³)（可能 TLE） =====
class Solution {
public:
    long long minimumCost(vector<int>& nums, vector<int>& cost, int k) {
        int n = nums.size();
        vector<long long> P(n + 1, 0), Q(n + 1, 0);  // 前綴和
        for (int i = 0; i < n; i++) {
            P[i + 1] = P[i] + nums[i];
            Q[i + 1] = Q[i] + cost[i];
        }
        const long long INF = LLONG_MAX / 2;
        vector<long long> prev(n + 1, INF), cur(n + 1);  // prev[i]：前 i 個切成 c − 1 段的最小成本
        prev[0] = 0;
        long long ans = INF;
        for (int c = 1; c <= n; c++) {               // 多記「已經切了幾段」
            fill(cur.begin(), cur.end(), INF);
            for (int i = c; i <= n; i++)             // 第 c 段是 [j, i - 1]
                for (int j = c - 1; j < i; j++)
                    if (prev[j] < INF)
                        cur[i] = min(cur[i], prev[j] + (P[i] + (long long)k * c) * (Q[i] - Q[j]));
            ans = min(ans, cur[n]);                  // 剛好切成 c 段
            swap(prev, cur);
        }
        return ans;
    }
};
// ===== 做法二：起點付到最後 O(n²) =====
class Solution {
public:
    long long minimumCost(vector<int>& nums, vector<int>& cost, int k) {
        int n = nums.size();
        vector<long long> P(n + 1, 0), Q(n + 1, 0);  // 前綴和
        for (int i = 0; i < n; i++) {
            P[i + 1] = P[i] + nums[i];
            Q[i + 1] = Q[i] + cost[i];
        }
        vector<long long> f(n + 1, LLONG_MAX);       // f[i]：前 i 個切完的最小成本
        f[0] = 0;
        for (int i = 1; i <= n; i++)                 // 最後一段是 [j, i - 1]
            for (int j = 0; j < i; j++)
                f[i] = min(f[i], f[j] + P[i] * (Q[i] - Q[j])
                                 + k * (Q[n] - Q[j]));  // 起點付「到最後」的 cost
        return f[n];
    }
};
