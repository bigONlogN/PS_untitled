#include <iostream>
#include <string>
using namespace std;

bool isMatch(string s, string p) {
    int sl = s.length(), pl = p.length();
    vector<vector<bool>> match(sl + 1, vector<bool>(pl + 1, false));
    match[0][0] = true; // empty string match empty pattern
    for (int i = 1; i <= pl; i++) // only star pattern allows empty string
        if (p[i-1] == '*') match[0][i] = match[0][i-1];
        else break;

    for (int i = 1; i <= sl; i++)
        for (int j = 1; j <= pl; j++) {
            if (s[i-1] == p[j-1] || p[j-1] == '?')
                match[i][j] = match[i-1][j-1];
            if (p[j-1] == '*')
                match[i][j] = match[i-1][j] || match[i][j-1];
        }
    return match[sl][pl];
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr); cout.tie(nullptr);
    return 0;
}
