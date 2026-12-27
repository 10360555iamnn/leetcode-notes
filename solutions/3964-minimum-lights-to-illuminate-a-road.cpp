// ===== 做法一：暴力逐格塗亮 O(n²)（TLE） =====
class Solution {
public:
    int minLights(vector<int>& lights) {
        int n = lights.size();
        vector<bool> lit(n, false);
        for (int i = 0; i < n; i++) {
            if (lights[i] == 0) continue;
            int L = max(0, i - lights[i]);
            int R = min(n - 1, i + lights[i]);
            for (int k = L; k <= R; k++) lit[k] = true;
        }
        int ans = 0, cover = -1;
        for (int i = 0; i < n; i++)
            if (!lit[i] && i > cover) { ans++; cover = i + 2; }
        return ans;
    }
};

// ===== 做法二：靜態差分陣列 + 前綴和 + 貪心覆蓋 O(n) =====
class Solution {
public:
    int minLights(vector<int>& lights) {
        static int diff[100005];
        int n = lights.size();
        memset(diff, 0, (n + 1) * sizeof(int));
        for (int i = 0; i < n; i++) {
            int v = lights[i];
            if (v > 0) {
                diff[max(0, i - v)]++;
                diff[min(n, i + v + 1)]--;
            }
        }
        int ans = 0, cur = 0, cover = -1;
        for (int i = 0; i < n; i++) {
            cur += diff[i];
            if (cur == 0 && i > cover) {
                ans++;
                cover = i + 2;
            }
        }
        return ans;
    }
};
