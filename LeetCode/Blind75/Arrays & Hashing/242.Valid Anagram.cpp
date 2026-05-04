#include <iostream>
#include <vector>
#include <unordered_set>
using namespace std;

class Solution {
public:
    bool isAnagram(string s, string t) {
        int ana1[26], ana2[26];
        for (int i = 0; i < s.size(); i++)
            ana1[s[i] - 'a']++;
        for (int i = 0; i < t.size(); i++)
            ana2[t[i] - 'a']++;
        for (int i = 0; i < 26; i++)
            if (ana1[i] != ana2[i]) return false;
        return true;
    }
};