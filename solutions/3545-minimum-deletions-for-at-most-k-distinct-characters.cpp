// ===== 做法一：雜湊表 + vector 排序 =====
class Solution {
public:
    int minDeletion(string s, int k) {
        unordered_map<char, int> freq;
        for (char c : s) freq[c]++;
        vector<int> counts;
        for (auto& [ch, cnt] : freq)
            counts.push_back(cnt);
        sort(counts.begin(), counts.end());
        int ans = 0;
        for (int i = 0; i < (int)counts.size() - k; i++)
            ans += counts[i];
        return ans;
    }
};

// ===== 做法二：26 格陣列原地收緊 O(1) 空間 =====
class Solution {
public:
    int minDeletion(string s, int k) {
        int cnt[26] = {};               // 記錄 26 個字母出現次數
        for (char c : s) cnt[c - 'a']++;
        int d = 0;                      // 不同字元的種類數
        for (int x : cnt) {
            if (x > 0) cnt[d++] = x;    // 非零次數收緊到前面
        }
        if (d <= k) return 0;           // 種類已經夠少，不用刪
        sort(cnt, cnt + d);             // 由小到大排序
        int ans = 0;
        for (int i = 0; i < d - k; i++) ans += cnt[i];
        return ans;
    }
};
