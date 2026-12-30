// ===== 做法一：雙層迴圈暴力 O(n² · L) =====
class Solution {
public:
    string kthDistinct(vector<string>& arr, int k) {
        int n = arr.size();
        for (int i = 0; i < n; ++i) {
            bool dup = false;
            for (int j = 0; j < n; ++j) {
                if (i != j && arr[i] == arr[j]) { dup = true; break; }
            }
            if (!dup && --k == 0) return arr[i];
        }
        return "";
    }
};

// ===== 做法二：string_view 雜湊表兩趟掃描 O(n · L) =====
class Solution {
public:
    string kthDistinct(vector<string>& arr, int k) {
        unordered_map<string_view, int> cnt;
        cnt.reserve(arr.size());
        for (const string& s : arr) {
            cnt[s]++;
        }
        for (const string& s : arr) {
            if (cnt[s] == 1 && --k == 0) {
                return s;
            }
        }
        return "";
    }
};
