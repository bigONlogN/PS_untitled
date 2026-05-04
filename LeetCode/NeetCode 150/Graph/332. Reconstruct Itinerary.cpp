#include <algorithm>
#include <vector>
#include <set>
#include <unordered_map>
#include <map>

using namespace std;

class Solution {
public:
    void backtrack(unordered_map<string, multiset<string>>& edge, const int ts, vector<string>& itinerary, bool& find) {
        if (itinerary.size() == ts + 1) {
            find = true;
            return;
        }
        string cur = itinerary.back();
        vector<string> neighbors(edge[cur].begin(), edge[cur].end());
        for (const string& neighbor : neighbors) { // set satisfy lexical order
            auto it = edge[cur].find(neighbor);
            if (it == edge[cur].end()) continue;
            // visited[{cur, neighbor}] = true;
            itinerary.push_back(neighbor);
            edge[cur].erase(it);
            backtrack(edge, ts, itinerary, find);
            edge[cur].insert({neighbor });
            if (find) return;
            itinerary.pop_back();
            // visited[{cur, neighbor}] = false;
        }
    }

    vector<string> findItinerary(vector<vector<string>>& tickets) {
        int ts = tickets.size();
        vector<string> result;
        result.push_back("JFK");
        unordered_map<string, multiset<string>> edge(2 * ts); // 공항 최대 2 * ts 개 가능
        bool find = false;
        for (int i = 0; i < ts; i++)
            edge[tickets[i][0]].insert(tickets[i][1]);
        backtrack(edge, ts, result, find);
        return result;
    }
};

int main(int argc, const char * argv[]) {
    Solution s;

}