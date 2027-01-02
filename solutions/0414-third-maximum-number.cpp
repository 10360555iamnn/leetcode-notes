// ===== 做法一：由大到小排序掃描 O(n log n) =====
class Solution {
public:
    int thirdMax(vector<int>& nums) {
        sort(nums.begin(), nums.end(), greater<int>());
        int distinct = 1;
        for (int i = 1; i < (int)nums.size(); ++i) {
            if (nums[i] != nums[i - 1]) {
                if (++distinct == 3) return nums[i];
            }
        }
        return nums[0];
    }
};

// ===== 做法二：三變數 + LLONG_MIN 哨兵單趟掃描 O(n) =====
class Solution {
public:
    int thirdMax(vector<int>& nums) {
        long long m1 = LLONG_MIN, m2 = LLONG_MIN, m3 = LLONG_MIN;
        for (int x : nums) {
            if (x == m1 || x == m2 || x == m3) continue;
            if (x > m1) {
                m3 = m2;
                m2 = m1;
                m1 = x;
            } else if (x > m2) {
                m3 = m2;
                m2 = x;
            } else if (x > m3) {
                m3 = x;
            }
        }
        return m3 == LLONG_MIN ? m1 : m3;
    }
};
