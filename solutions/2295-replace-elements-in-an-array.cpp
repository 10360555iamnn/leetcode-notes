// ===== 做法一：每次從頭找（TLE） =====
class Solution {
public:
    vector<int> arrayChange(vector<int>& nums, vector<vector<int>>& operations) {   // 每次從頭找，O(n·m)，會超時，僅供理解
        for (auto& op : operations) {
            for (int i = 0; i < nums.size(); i++)
                if (nums[i] == op[0]) {              // 從頭一格一格找舊數字
                    nums[i] = op[1];                 // 換成新數字
                    break;
                }
        }
        return nums;
    }
};

// ===== 做法二：雜湊表記位置 =====
class Solution {
public:
    vector<int> arrayChange(vector<int>& nums, vector<vector<int>>& operations) {
        unordered_map<int, int> pos;                 // 數字 → 位置
        for (int i = 0; i < nums.size(); i++) pos[nums[i]] = i;
        for (auto& op : operations) {
            int i = pos[op[0]];                      // 舊數字在哪一格
            nums[i] = op[1];                         // 換成新數字
            pos[op[1]] = i;                          // 新數字記在同一格
        }
        return nums;
    }
};
