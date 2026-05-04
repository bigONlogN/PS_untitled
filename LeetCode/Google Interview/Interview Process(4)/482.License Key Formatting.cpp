#include <iostream>
#include <algorithm>
#include <vector>
using namespace std;

class Solution {
public:
    string licenseKeyFormatting(string s, int k) {
        int num_non_dash = 0, first_group;
        string non_dash, result;
        char ch;
        for (int i = 0; i < s.length(); i++)
            if (s[i] != '-') {
                num_non_dash++;
                ch = (s[i] >= 'a' && s[i] <= 'z') ? s[i] - ('a' - 'A') : s[i];
                non_dash += ch;
            }
        first_group = num_non_dash % k;
        if (!num_non_dash) return "";
        for (int i = 0; i < non_dash.length(); i++) {
            result.push_back(non_dash[i]);
            if (result.length() == first_group) { result.push_back('-'); continue; }
            if ((i + 1 - first_group) % k == 0) result.push_back('-');
        }
        if (result.back() == '-') result.pop_back();
        return result;
    }
};