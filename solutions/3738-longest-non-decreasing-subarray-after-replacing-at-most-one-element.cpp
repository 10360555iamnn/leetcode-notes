// ===== 做法一：每一格都換換看（TLE） =====
class Solution {
    int longest(vector<int>& a) {                        // 從頭數一次：最長的非遞減子陣列
        int best = 1, len = 1;
        for (int k = 1; k < (int)a.size(); k++) {
            len = a[k - 1] <= a[k] ? len + 1 : 1;
            best = max(best, len);
        }
        return best;
    }
public:
    int longestSubarray(vector<int>& nums) {
        int n = nums.size(), ans = longest(nums);        // 不換的情況
        for (int i = 0; i < n; i++) {                    // 每一格都試著換掉
            int old = nums[i];
            if (i > 0) {                                 // 換成左鄰的數字
                nums[i] = nums[i - 1];
                ans = max(ans, longest(nums));
            }
            if (i + 1 < n) {                             // 換成右鄰的數字
                nums[i] = nums[i + 1];
                ans = max(ans, longest(nums));
            }
            nums[i] = old;                               // 換回來
        }
        return ans;
// ===== 做法二：左右延伸長度 O(n) =====
class Solution {
public:
    int longestSubarray(vector<int>& nums) {
        int n = nums.size();
        vector<int> L(n, 1), R(n, 1);                    // 每格自己就是長度 1
        for (int i = 1; i < n; i++)                      // L[i]：以 i 結尾，往左延伸多長
            if (nums[i - 1] <= nums[i]) L[i] = L[i - 1] + 1;
        for (int i = n - 2; i >= 0; i--)                 // R[i]：以 i 開頭，往右延伸多長
            if (nums[i] <= nums[i + 1]) R[i] = R[i + 1] + 1;
        int ans = 1;
        for (int i = 0; i < n; i++) {                    // 換掉第 i 格
            if (i > 0) ans = max(ans, L[i - 1] + 1);      // 只接左邊
            if (i + 1 < n) ans = max(ans, R[i + 1] + 1);  // 只接右邊
            if (i > 0 && i + 1 < n && nums[i - 1] <= nums[i + 1])
                ans = max(ans, L[i - 1] + 1 + R[i + 1]);  // 兩邊都接
        }
        return ans;
    }
};
