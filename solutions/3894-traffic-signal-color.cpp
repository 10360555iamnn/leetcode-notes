// ===== 寫法一：巢狀 if-else =====
class Solution {
public:
    string trafficSignal(int timer) {
        if (timer == 0) {
            return "Green";
        } else {
            if (timer == 30) {
                return "Orange";
            } else if (timer > 30 && timer <= 90) {
                return "Red";
            } else {
                return "Invalid";
            }
        }
    }
};

// ===== 寫法二：早回傳 O(1) =====
class Solution {
public:
    string trafficSignal(int timer) {
        if (timer == 0) return "Green";
        if (timer == 30) return "Orange";
        if (timer > 30 && timer <= 90) return "Red";
        return "Invalid";
    }
};
