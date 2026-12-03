// ===== 兩層拓撲排序 =====
class Solution {
public:
    vector<int> topo(vector<vector<int>>& adj, vector<int>& indeg) {
        queue<int> q;                                     // 排隊區
        for (int i = 0; i < adj.size(); i++) if (indeg[i] == 0) q.push(i);
        vector<int> order;
        while (!q.empty()) {
            int x = q.front(); q.pop();                   // 拿出最前面
            order.push_back(x);
            for (int y : adj[x]) if (--indeg[y] == 0) q.push(y);
        }
        if (order.size() < adj.size()) order.clear();     // 有環
        return order;
    }
    vector<int> sortItems(int n, int m, vector<int>& group,
                          vector<vector<int>>& beforeItems) {
        for (int i = 0; i < n; i++) if (group[i] == -1) group[i] = m++;
        vector<vector<int>> itemAdj(n), groupAdj(m), members(m);
        vector<int> itemIn(n), groupIn(m);                // 入度
        for (int i = 0; i < n; i++)
            for (int b : beforeItems[i]) {
                itemAdj[b].push_back(i); itemIn[i]++;     // b → i
                int gb = group[b], gi = group[i];
                if (gb != gi) { groupAdj[gb].push_back(gi); groupIn[gi]++; }
            }
        vector<int> itemOrder = topo(itemAdj, itemIn);
        vector<int> groupOrder = topo(groupAdj, groupIn);
        if (itemOrder.empty() || groupOrder.empty()) return {};
        for (int x : itemOrder) members[group[x]].push_back(x);   // 裝箱
        vector<int> ans;
        for (int g : groupOrder)
            for (int x : members[g]) ans.push_back(x);    // 倒出
        return ans;
    }
};
