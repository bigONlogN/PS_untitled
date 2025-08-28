#include <iostream>
#include <vector>
#include <string>
#include <unordered_set>
#define MAX_WORD 10
using namespace std;

void backtrack(const string& s, const unordered_set<string>& dict, vector<string>& result, string& temp, int idx) {
    if (idx == s.size() - 1) {
        result.push_back(temp);
        return;
    }
    for (int i = idx + 1; i <= idx + MAX_WORD; ++i) {
        if (i >= s.size()) break;
        string substring = s.substr(idx + 1, i - idx);
        if (dict.count(substring)) {
            temp.size() ? temp.append(' ' + substring) : temp.append(substring);
            backtrack(s, dict, result, temp, i);
            temp.size() == substring.size() ? temp.resize(0) : temp.resize(temp.size() - substring.size() - 1);
        }
    }
}

vector<string> wordBreak(string s, vector<string>& wordDict) {
    vector<string> result;
    unordered_set<string> dict(wordDict.begin(), wordDict.end());
    string temp = "";
    backtrack(s, dict, result, temp, -1);
    return result;
}

int main() {
    ios::sync_with_stdio(false);
    cout.tie(nullptr);
    return 0;
}
