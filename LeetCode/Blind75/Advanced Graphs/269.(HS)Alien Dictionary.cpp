// https://neetcode.io/problems/foreign-dictionary?list=blind75
#include <iostream>
#include <unordered_map>
#include <unordered_set>
using namespace std;

class Solution {
public:
    string alienOrder(vector<string>& words) {
        int ws = words.size();
        char pre_c, post_c, ch;
        string result;
        unordered_map<char, unordered_set<char>> edges;
        unordered_set<char> seen;

        for (int i = 0; i < ws; i++)
            for (int j = 0; j < words[i].size(); j++)
                seen.insert(words[i][j]);

        for (int wi = 0; wi < ws - 1; wi++)
            for (int ci = 0; ci < words[wi].size(); ci++) {
                if (ci >= words[wi+1].size()) return "";
                pre_c = words[wi][ci];
                post_c = words[wi+1][ci];
                if (pre_c == post_c) continue;
                auto it = edges.find(post_c);
                if (it != edges.end() && it->second.count(pre_c)) return "";
                edges[pre_c].insert(post_c);
                break;
            }

        unordered_map<char, int> indegree;
        for (auto e : edges)
            for (auto c : e.second)
                indegree[c]++;

        queue<char> q;
        for (auto sc: seen)
            if (!indegree[sc]) q.push(sc);
        while (!q.empty()) {
            ch = q.front(); q.pop();
            result.push_back(ch);
            for (auto nextC : edges[ch])
                if (--indegree[nextC] == 0) q.push(nextC);
        }

        // 사이클 확인 로직
        return seen.size() == result.size() ? result : "";
    }
};

int main() {
    return 0;
}
