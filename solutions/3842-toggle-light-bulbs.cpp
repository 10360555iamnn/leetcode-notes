// ===== 做法一：雜湊表計次 + 排序 =====
class Solution {
public:
    vector<int> toggleLightBulbs(vector<int>& bulbs) {
        unordered_map<int, int> cnt;
        for (int x : bulbs) cnt[x]++;
        vector<int> ans;
        for (auto& [x, c] : cnt)
            if (c % 2 == 1) ans.push_back(x);
        sort(ans.begin(), ans.end());
        return ans;
    }
};

// ===== 做法二：bool on[101] 固定陣列（免排序） =====
class Solution {
public:
    vector<int> toggleLightBulbs(vector<int>& bulbs) {
        bool on[101] = {};              // 編號 1~100，全部預設關閉
        for (int x : bulbs)
            on[x] = !on[x];             // 切換亮暗狀態
        vector<int> ans;
        for (int i = 1; i <= 100; i++)
            if (on[i]) ans.push_back(i);// 由小到大掃，天然有序
        return ans;
    }
};
