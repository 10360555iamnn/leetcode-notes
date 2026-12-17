// ===== 做法一：每一格都換換看（TLE） =====
class Solution {
    int longest(vector<long long>& a) {               // 從頭數一次：最長的等差子陣列
        int n = a.size(), best = min(n, 2), len = 2;
        for (int k = 2; k < n; k++) {
            len = a[k] - a[k - 1] == a[k - 1] - a[k - 2] ? len + 1 : 2;
            best = max(best, len);
        }
        return best;
    }
public:
    int longestArithmetic(vector<int>& nums) {
        int n = nums.size();
        vector<long long> a(nums.begin(), nums.end());
        int ans = longest(a);                             // 不換的情況
        for (int i = 0; i < n; i++) {                     // 每一格都試著換掉
            vector<long long> cand;                       // 值得試的數字
            if (i >= 2) cand.push_back(2 * a[i - 1] - a[i - 2]);      // 接上左邊的等差段
            if (i + 2 < n) cand.push_back(2 * a[i + 1] - a[i + 2]);   // 接上右邊的等差段
            if (i > 0 && i + 1 < n && (a[i + 1] - a[i - 1]) % 2 == 0)
                cand.push_back((a[i - 1] + a[i + 1]) / 2);            // 左右鄰居的正中間
            long long old = a[i];
            for (long long v : cand) {
                a[i] = v;
                ans = max(ans, longest(a));               // 再從頭數一次
            }
            a[i] = old;                                   // 換回來
        }
        return ans;
    }
};
// ===== 做法二：左右等差段 O(n) =====
class Solution {
public:
    int longestArithmetic(vector<int>& nums) {
        int n = nums.size();
        vector<int> L(n, 2), R(n, 2);                // 任兩個數字就是等差
        L[0] = R[n - 1] = 1;                         // 頭尾只有自己
        for (int i = 2; i < n; i++)                  // L[i]：以 i 結尾的最長等差段
            if (nums[i] - nums[i - 1] == nums[i - 1] - nums[i - 2])
                L[i] = L[i - 1] + 1;
        for (int i = n - 3; i >= 0; i--)             // R[i]：以 i 開頭的最長等差段
            if (nums[i + 1] - nums[i] == nums[i + 2] - nums[i + 1])
                R[i] = R[i + 1] + 1;
        int ans = 2;
        for (int i = 0; i < n; i++) {                // 換掉第 i 格
            if (i > 0) ans = max(ans, L[i - 1] + 1);      // 只接左邊
            if (i + 1 < n) ans = max(ans, R[i + 1] + 1);  // 只接右邊
            if (i == 0 || i == n - 1) continue;      // 兩邊都接：要有兩個鄰居
            int gap = nums[i + 1] - nums[i - 1];
            if (gap % 2 != 0) continue;              // 正中間不是整數
            int d = gap / 2, len = 3;
            if (i >= 2 && nums[i - 1] - nums[i - 2] == d)
                len += L[i - 1] - 1;                 // 左段公差相同，整段接過來
            if (i + 2 < n && nums[i + 2] - nums[i + 1] == d)
                len += R[i + 1] - 1;                 // 右段也一樣
            ans = max(ans, len);
        }
        return ans;
    }
};
