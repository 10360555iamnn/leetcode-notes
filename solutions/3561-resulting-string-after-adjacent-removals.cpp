// ===== 做法一：每次從頭找（可能 TLE） =====
class Solution {
public:
    string resultingString(string s) {              // 每次都從頭找，O(n²)，可能會超時，僅供理解
        bool found = true;
        while (found) {
            found = false;
            for (int i = 0; i + 1 < s.size(); i++) {
                int d = abs(s[i] - s[i + 1]);
                if (d == 1 || d == 25) {            // 找到最左邊能消的一對
                    s.erase(i, 2);                  // 消掉，後面往左移
                    found = true;
                    break;                          // 再從頭找一次
                }
            }
        }
        return s;
    }
};

// ===== 做法二：堆疊 O(n) =====
class Solution {
public:
    string resultingString(string s) {
        string st;                                  // 用字串當堆疊
        for (char c : s) {
            if (!st.empty()) {
                int d = abs(st.back() - c);         // 頂端和新字母差多少
                if (d == 1 || d == 25) {            // 連續（a、z 也算）
                    st.pop_back();                  // 一起消掉
                    continue;
                }
            }
            st.push_back(c);                        // 不能消就放上去
        }
        return st;
    }
};
