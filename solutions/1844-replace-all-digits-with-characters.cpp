// ===== 做法一：另外組新字串 =====
class Solution {
public:
    string replaceDigits(string s) {
        string ans = "";
        for (int i = 0; i < s.size(); i++) {
            if (i % 2 == 0) ans += s[i];
            else ans += char(s[i - 1] + (s[i] - '0'));
        }
        return ans;
    }
};

// ===== 做法二：直接改原字串 =====
class Solution {
public:
    string replaceDigits(string s) {
        for (int i = 1; i < s.size(); i += 2) {   // 只看奇數位置
            int x = s[i] - '0';                   // 數字字元 → 整數
            s[i] = s[i - 1] + x;                  // 前一個字母往後數 x 格
        }
        return s;
    }
};
