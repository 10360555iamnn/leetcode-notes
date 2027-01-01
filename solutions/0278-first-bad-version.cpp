// ===== 做法一：線性掃描 O(n)（TLE） =====
class Solution {
public:
    int firstBadVersion(int n) {
        for (int i = 1; i <= n; ++i) {
            if (isBadVersion(i)) {
                return i;
            }
        }
        return n;
    }
};

// ===== 做法二：二分搜尋找左邊界 O(log n) =====
class Solution {
public:
    int firstBadVersion(int n) {
        int left = 1, right = n;
        while (left < right) {
            int mid = left + (right - left) / 2;
            if (isBadVersion(mid)) {
                right = mid;
            } else {
                left = mid + 1;
            }
        }
        return left;
    }
};
