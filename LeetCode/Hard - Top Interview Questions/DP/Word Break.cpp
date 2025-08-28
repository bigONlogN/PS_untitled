#include <iostream>
#include <vector>
#include <string>
#include <unordered_set>
using namespace std;

bool wordBreak(string s, vector<string>& wordDict) {
    int size = s.size();
    bool matched;
    unordered_set<string> dict(wordDict.begin(), wordDict.end());
    unordered_set<int> matchedIdx;
    matchedIdx.insert(-1);
    for (int i = 0; i < size; i++) {
        matched = false;
        for (auto idx : matchedIdx)
            if (dict.find(s.substr(idx + 1, i - idx)) != dict.end()) {
                matched = true;
                break;
            }
        if (matched) matchedIdx.insert(i);
    }
    return matchedIdx.count(size - 1);
}

int main() {
    ios::sync_with_stdio(false);
    cout.tie(nullptr);
    return 0;
}
