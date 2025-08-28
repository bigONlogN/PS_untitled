#include <iostream>
#include <vector>
#include <string>
using namespace std;

bool isPalin(string& s) {
    bool isPalin = true;
    int len = s.length(), halfLen = len / 2;
    for (int i = 0; i < halfLen; i++)
        if (s[i] != s[len -1 - i]) { isPalin = false;  break; }
    return isPalin;
}

void backtrack(const string& s, vector<vector<string>>& result, vector<string>& word, int idx) {
    if (idx == s.size() -1) {
        result.push_back(word);
        return;
    }
    for (int i = idx + 1; i < s.size(); i++) {
        string sub = s.substr(idx + 1, i - idx);
        if (isPalin(sub)) {
            word.push_back(sub);
            backtrack(s, result, word, i);
            word.pop_back();
        }
    }
}

vector<vector<string>> partition(string s) {
    vector<vector<string>> result;
    vector<string> word;
    backtrack(s, result, word, -1);
    return result;
}

int main() {
    ios::sync_with_stdio(false);
    cout.tie(nullptr);
    return 0;
}
