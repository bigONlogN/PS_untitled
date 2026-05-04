#include <iostream>
#include <string>
using namespace std;

struct PTN {
    char c;
    bool isStar;
};

bool isMatch(string s, string p) {
    int sl = s.length(), pl = p.length();
    vector<vector<bool>> match(sl + 1, vector<bool>(pl + 1, false));
    vector<PTN> pt; pt.reserve(pl + 1);
    for (int i = 0; i < pl; i++) {
        if (p[i] != '*') pt.push_back({p[i], false});
        else pt.back().isStar = true;
    }
    pl = pt.size();
    match[0][0] = true; // empty string match empty pattern
    for (int i = 1; i <= pl; i++) // only star pattern allows empty string
        if (pt[i - 1].isStar) match[0][i] = match[0][i-1];
        else break;

    for (int i = 1; i <= sl; i++)
        for (int j = 1; j <= pl; j++) {
            if (!pt[j-1].isStar && (pt[j-1].c == '.' || s[i-1] == pt[j-1].c))
                match[i][j] = match[i-1][j-1];
            if (pt[j-1].isStar) {
                match[i][j] = match[i][j-1]; // star choose zero character
                if (pt[j-1].c == '.' || s[i-1] == pt[j-1].c) // star choose character
                    match[i][j] = match[i-1][j] || match[i][j-1];
            }
        }
    return match[sl][pl];
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr); cout.tie(nullptr);
    return 0;
}
