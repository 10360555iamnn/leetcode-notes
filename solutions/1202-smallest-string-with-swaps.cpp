// ===== 並查集 + 每組排序 =====
class Solution {
public:
    vector<int> parent;                                   // 每個位置的上司
    int find(int x) {                                     // 找老大
        if (parent[x] != x) parent[x] = find(parent[x]);  // 路徑壓縮
        return parent[x];
    }
    string smallestStringWithSwaps(string s,
                                   vector<vector<int>>& pairs) {
        int n = s.size();
        parent.resize(n);
        for (int i = 0; i < n; i++) parent[i] = i;        // 一開始自己是老大
        for (auto& p : pairs)
            parent[find(p[0])] = find(p[1]);              // 合併兩組的老大
        vector<vector<int>> group(n);                     // 每一組有哪些位置
        for (int i = 0; i < n; i++)
            group[find(i)].push_back(i);                  // 依老大分組
        for (auto& pos : group) {
            string ch;
            for (int i : pos) ch += s[i];                 // 拿出這組的字母
            sort(ch.begin(), ch.end());                   // 字母排序
            for (int k = 0; k < pos.size(); k++)
                s[pos[k]] = ch[k];                        // 由小到大放回
        }
        return s;
    }
};
