// ===== 做法一：有序集合 set 去重排序 =====
class Solution {
public:
    int secondHighest(string s) {
        set<int> st;
        for (char c : s) {
            if (c >= '0' && c <= '9') {
                st.insert(c - '0');
            }
        }
        if (st.size() < 2) return -1;
        auto it = st.end();
        --it; --it;
        return *it;
    }
};

// ===== 做法二：冠亞軍雙變數單趟掃描 O(n) =====
class Solution {
public:
    int secondHighest(string s) {
        int first = -1, second = -1;
        for (char c : s) {
            if (c >= '0' && c <= '9') {
                int d = c - '0';
                if (d > first) {
                    second = first;
                    first = d;
                } else if (d < first && d > second) {
                    second = d;
                }
            }
        }
        return second;
    }
};
