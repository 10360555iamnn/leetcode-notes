// ===== 做法一：一個一個檢查（TLE） =====
class Solution {
public:
    int nthUglyNumber(int n, int a, int b, int c) {   // 答案可能到 20 億，會超時，僅供理解
        int x = 0;
        while (n > 0) {
            x++;                                      // 從 1 開始一個一個檢查
            if (x % a == 0 || x % b == 0 || x % c == 0)
                n--;                                  // 是醜數，數到第 n 個就停
        }
        return x;
    }
};

// ===== 做法二：二分搜尋 + 排容原理 =====
class Solution {
public:
    long long lcm(long long p, long long q) {        // 最小公倍數
        return p / gcd(p, q) * q;
    }
    int nthUglyNumber(int n, int a, int b, int c) {
        long long ab = lcm(a, b);                    // 兩兩重疊
        long long bc = lcm(b, c);
        long long ac = lcm(a, c);
        long long abc = lcm(ab, c);                  // 三個都重疊
        long long l = 1, r = 2000000000;             // 答案範圍
        while (l < r) {
            long long x = (l + r) / 2;               // 猜中間
            long long cnt = x / a + x / b + x / c;   // 先全部加
            cnt -= x / ab + x / bc + x / ac;         // 減掉兩兩重疊
            cnt += x / abc;                          // 加回三個重疊
            if (cnt >= n)
                r = x;                               // 夠了，往左
            else
                l = x + 1;                           // 不夠，往右
        }
        return l;
    }
};
