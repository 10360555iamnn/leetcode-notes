// ===== 做法一：暴力枚舉所有子字串 O(n²)（TLE） =====
class Solution {
public:
    long long appealSum(string s) {
        int n = s.size();
        long long ans = 0;
        for (int i = 0; i < n; i++) {
            int seen[26] = {}, cnt = 0;
            for (int j = i; j < n; j++) {
                int c = s[j] - 'a';
                if (!seen[c]) { seen[c] = 1; cnt++; }
                ans += cnt;
            }
        }
        return ans;
    }
};

// ===== 做法二：依結尾遞推 + last[26] O(n) =====
class Solution {
public:
    long long appealSum(string s) {
        int last[26];
        fill(last, last + 26, -1);          // 還沒出現過記為 -1
        long long ans = 0, cur = 0;         // cur = 以 i 結尾的總引力
        for (int i = 0; i < (int)s.size(); i++) {
            int c = s[i] - 'a';
            cur += i - last[c];             // 多出 (i - last[c]) 個 +1
            ans += cur;
            last[c] = i;                    // 更新這個字母最新位置
        }
        return ans;
    }
};
