#include <iostream>
#include <queue>
#include <sstream>
#include <unordered_map>
using namespace std;

vector<vector<string>> groupAnagrams(vector<string>& strs) {
    vector<vector<string>> result;
    result.reserve(strs.size());
    unordered_map<string, vector<string>> anagrams;
    for (int i = 0; i < strs.size(); i++) {
        string s = strs[i];
        sort(s.begin(), s.end());
        anagrams[s].push_back(strs[i]);
    }
    for (const auto& anagram: anagrams)
        result.push_back( anagram.second );
    return result;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr); cout.tie(nullptr);
    return 0;
}
