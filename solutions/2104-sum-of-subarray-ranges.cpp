// ===== 做法一：固定左端往右延伸 O(n²) =====
class Solution {
public:
    long long subArrayRanges(vector<int>& nums) {
        int n = nums.size();
        long long ans = 0;
        for (int l = 0; l < n; l++) {                     // 固定左端
            int mx = nums[l], mn = nums[l];
            for (int r = l; r < n; r++) {                 // 往右一格一格延伸
                mx = max(mx, nums[r]);                    // 邊走邊更新最大和最小
                mn = min(mn, nums[r]);
                ans += (long long)mx - mn;                // 這一段的範圍
            }
        }
        return ans;
    }
};
// ===== 做法二：單調堆疊 O(n) =====
class Solution {
public:
    long long subArrayRanges(vector<int>& nums) {
        long long big = total(nums);                      // 每段最大值的總和
        for (int& x : nums) x = -x;                       // 全部變號：最小變最大
        long long small = -total(nums);                   // 每段最小值的總和
        return big - small;
    }
    long long total(vector<int>& a) {                     // 每段最大值的總和
        int n = a.size();
        long long sum = 0;
        vector<int> st;                                   // 堆疊存位置，數值由底往頂變小
        for (int r = 0; r <= n; r++) {                    // r == n：結尾當成最高的牆
            while (!st.empty() && (r == n || a[st.back()] <= a[r])) {
                int i = st.back(); st.pop_back();         // a[i] 的右牆是 r
                int l = st.empty() ? -1 : st.back();      // 左牆是新的頂端
                sum += (long long)a[i] * (i - l) * (r - i);
            }
            st.push_back(r);
        }
        return sum;
    }
};
