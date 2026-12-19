// ===== 做法一：真的接起來比 =====
class Solution {
public:
    bool isPrefixString(string s, vector<string>& words) {
        string t = "";
        for (string& w : words) {
            t += w;
            if (t.size() >= s.size()) return t == s;
        }
        return false;
    }
};

// ===== 做法二：一個指標逐字比對 O(1) 空間 =====
class Solution {
public:
    bool isPrefixString(string s, vector<string>& words) {
        int i = 0;                                   // s 比到第幾個字
        for (string& w : words) {
            for (char c : w) {
                if (i == s.size() || s[i] != c) return false;
                i++;
            }
            if (i == s.size()) return true;          // 剛好在接縫結束
        }
        return false;                                // 單字用完，s 還有剩
    }
};
