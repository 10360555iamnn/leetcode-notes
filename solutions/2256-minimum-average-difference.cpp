// ===== 做法一：每次重算（TLE） =====
class Solution {
public:
    int minimumAverageDifference(vector<int>& nums) {   // 每一刀都重算兩邊的和，O(n²)，會超時，僅供理解
        int n = nums.size(), ans = 0;
        long long best = LLONG_MAX;
        for (int i = 0; i < n; i++) {
            long long left = 0, right = 0;
            for (int j = 0; j <= i; j++) left += nums[j];       // 重算左邊
            for (int j = i + 1; j < n; j++) right += nums[j];   // 重算右邊
            long long a = left / (i + 1);
            long long b = (i < n - 1) ? right / (n - i - 1) : 0;   // 右邊沒有數字 → 0
            long long d = llabs(a - b);
            if (d < best) { best = d; ans = i; }
        }
        return ans;
    }
};

// ===== 做法二：總和 − 左邊 O(n) =====
class Solution {
public:
    int minimumAverageDifference(vector<int>& nums) {
        int n = nums.size();
        long long total = 0, left = 0;       // 總和可能到 100 億
        for (int x : nums) total += x;
        int ans = 0;
        long long best = LLONG_MAX;          // 目前最小的差
        for (int i = 0; i < n; i++) {
            left += nums[i];                 // 左邊的和
            long long a = left / (i + 1);
            long long b = 0;                 // 右邊沒有數字 → 0
            if (i < n - 1) b = (total - left) / (n - i - 1);
            long long d = llabs(a - b);
            if (d < best) { best = d; ans = i; }
        }
        return ans;
    }
};
