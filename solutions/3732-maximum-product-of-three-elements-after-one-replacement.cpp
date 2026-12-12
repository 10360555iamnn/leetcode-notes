// ===== 做法一：排序 O(n log n) =====
class Solution {
public:
    long long maxProduct(vector<int>& nums) {
        sort(nums.begin(), nums.end(), [](int x, int y) {
            return abs(x) > abs(y);          // 絕對值大的排前面
        });
        long long a = abs(nums[0]), b = abs(nums[1]);   // 前兩名
        return a * b * 100000;               // 換掉的那個數用 100000 或 -100000
    }
};

// ===== 做法二：掃一遍 O(n) =====
class Solution {
public:
    long long maxProduct(vector<int>& nums) {
        long long a = 0, b = 0;              // 絕對值的第一名、第二名
        for (int x : nums) {
            long long v = abs(x);            // 只看大小，不看正負
            if (v > a) { b = a; a = v; }     // 舊的第一名變第二名
            else if (v > b) b = v;
        }
        return a * b * 100000;               // 換掉的那個數用 100000 或 -100000
    }
};
