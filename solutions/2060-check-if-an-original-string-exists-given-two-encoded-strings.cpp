// ===== 做法一：全部展開再比（TLE） =====
class Solution {
    // 一個「樣子」：字母照抄；一串數字展開成一串問號，只記個數（存成負數）
    void split(string& s, int q, int e, int sum, set<int>& sums) {   // 數字串的每種拆法
        if (q == e) { sums.insert(sum); return; }
        for (int k = q, v = 0; k < e; k++) {
            v = v * 10 + (s[k] - '0');
            split(s, k + 1, e, sum + v, sums);
        }
    }
    void expand(string& s, int p, vector<int>& cur, vector<vector<int>>& out) {
        if (p == s.size()) { out.push_back(cur); return; }
        if (!isdigit(s[p])) {                                         // 字母照抄
            cur.push_back(s[p]);
            expand(s, p + 1, cur, out);
            cur.pop_back();
            return;
        }
        int e = p;
        while (e < s.size() && isdigit(s[e])) e++;
        set<int> sums;
        split(s, p, e, 0, sums);
        for (int c : sums) {                                          // 每種問號個數都試
            cur.push_back(-c);
            expand(s, e, cur, out);
            cur.pop_back();
        }
    }
    bool match(vector<int>& x, vector<int>& y) {                      // 兩個樣子逐字比對
        int i = 0, j = 0, qx = 0, qy = 0;                             // qx、qy：還沒用完的問號
        while (true) {
            if (qx == 0 && i < x.size() && x[i] < 0) { qx = -x[i++]; continue; }
            if (qy == 0 && j < y.size() && y[j] < 0) { qy = -y[j++]; continue; }
            bool ex = qx == 0 && i == x.size(), ey = qy == 0 && j == y.size();
            if (ex || ey) return ex && ey;                            // 要一起結束
            if (qx > 0 && qy > 0) { int t = min(qx, qy); qx -= t; qy -= t; }
            else if (qx > 0) { qx--; j++; }                           // 問號對字母
            else if (qy > 0) { qy--; i++; }
            else if (x[i] != y[j]) return false;                      // 字母對字母
            else { i++; j++; }
        }
    }
public:
    bool possiblyEquals(string s1, string s2) {
        vector<vector<int>> A, B;
        vector<int> cur;
        expand(s1, 0, cur, A);                                        // 列出所有可能的樣子
        expand(s2, 0, cur, B);
        for (auto& x : A)
            for (auto& y : B)                                         // 兩兩比對
                if (match(x, y)) return true;
        return false;
    }
};
// ===== 做法二：差距記憶化（每筆重開陣列） =====
class Solution {
public:
    string a, b;
    vector<char> memo;                                     // 0 沒算過、1 可以、2 不行
    bool possiblyEquals(string s1, string s2) {
        a = s1; b = s2;
        memo.assign(41 * 41 * 2001, 0);
        return dfs(0, 0, 0);
    }
    bool dfs(int i, int j, int d) {                        // d = a 多產生的字元數
        if (i == a.size() && j == b.size()) return d == 0;
        char& m = memo[(i * 41 + j) * 2001 + d + 1000];    // d 可能是負的，加 1000
        if (m) return m == 1;
        bool ok = false;
        if (i < a.size() && isdigit(a[i])) {               // a 的數字：可以拆成好幾段
            for (int k = i, v = 0; k < a.size() && isdigit(a[k]) && !ok; k++) {
                v = v * 10 + (a[k] - '0');
                ok = dfs(k + 1, j, d + v);
            }
        } else if (j < b.size() && isdigit(b[j])) {        // b 的數字
            for (int k = j, v = 0; k < b.size() && isdigit(b[k]) && !ok; k++) {
                v = v * 10 + (b[k] - '0');
                ok = dfs(i, k + 1, d - v);
            }
        } else if (d > 0) {                                // a 領先：b 的字母對上問號
            ok = j < b.size() && dfs(i, j + 1, d - 1);
        } else if (d < 0) {                                // b 領先：a 的字母對上問號
            ok = i < a.size() && dfs(i + 1, j, d + 1);
        } else {                                           // 打平：兩個字母要一樣
            ok = i < a.size() && j < b.size() && a[i] == b[j] && dfs(i + 1, j + 1, 0);
        }
        m = ok ? 1 : 2;
        return ok;
    }
};
// ===== 做法三：只記走過沒＋共用位元陣列 =====
class Solution {
public:
    string a, b;
    int n, m;
    static inline uint64_t seen[41 * 41 * 2000 / 64 + 1];  // 一個狀態一個位元：走過沒
    bool possiblyEquals(string s1, string s2) {
        a = s1; b = s2; n = a.size(); m = b.size();
        int words = (n + 1) * (m + 1) * 2000 / 64 + 1;     // 這一筆用得到的整數個數
        memset(seen, 0, words * 8);                        // 只清用得到的部分
        return dfs(0, 0, 0);
    }
    bool dfs(int i, int j, int d) {                        // d = a 多產生的字元數
        if (i == n && j == m) return d == 0;
        int id = (i * (m + 1) + j) * 2000 + d + 1000;      // d 可能是負的，加 1000
        if (seen[id / 64] >> (id % 64) & 1) return false;  // 走過 = 失敗過
        seen[id / 64] |= 1ULL << (id % 64);
        if (i < n && isdigit(a[i])) {                      // a 的數字：可以拆成好幾段
            for (int k = i, v = 0; k < n && isdigit(a[k]); k++) {
                v = v * 10 + (a[k] - '0');
                if (dfs(k + 1, j, d + v)) return true;
            }
            return false;
        }
        if (j < m && isdigit(b[j])) {                      // b 的數字
            for (int k = j, v = 0; k < m && isdigit(b[k]); k++) {
                v = v * 10 + (b[k] - '0');
                if (dfs(i, k + 1, d - v)) return true;
            }
            return false;
        }
        if (d > 0) return j < m && dfs(i, j + 1, d - 1);   // a 領先：b 的字母對到問號
        if (d < 0) return i < n && dfs(i + 1, j, d + 1);   // b 領先：a 的字母對到問號
        return i < n && j < m && a[i] == b[j] && dfs(i + 1, j + 1, 0);
    }
};
