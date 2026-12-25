// ===== 做法一：枚舉 16 組合 + 位元遮罩 O(1) =====
class Solution {
public:
    int flipLights(int n, int presses) {
        int m = min(n, 6), full = (1 << m) - 1;
        bool seen[64] = {};
        int ans = 0;
        for (int mask = 0; mask < 16; mask++) {
            int b1 = mask & 1, b2 = (mask >> 1) & 1;
            int b3 = (mask >> 2) & 1, b4 = (mask >> 3) & 1;
            int cnt = b1 + b2 + b3 + b4;
            if (cnt > presses || (presses - cnt) % 2 != 0) continue;
            int st = full;
            if (b1) st ^= full;
            if (b2) st ^= 0b101010 & full;
            if (b3) st ^= 0b010101 & full;
            if (b4) st ^= 0b001001 & full;
            if (!seen[st]) { seen[st] = true; ans++; }
        }
        return ans;
    }
};

// ===== 做法二：數學分類公式 O(1) =====
class Solution {
public:
    int flipLights(int n, int presses) {
        if (presses == 0) return 1;
        if (n == 1) return 2;
        if (n == 2) return presses == 1 ? 3 : 4;
        return presses == 1 ? 4 : (presses == 2 ? 7 : 8);
    }
};
