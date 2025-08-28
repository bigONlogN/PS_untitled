#include <iostream>
#include <string>
#include <vector>
using namespace std;

void backtrack(int open, int close, int n, vector<string>& result, string& temp) {
    if (open == close && close == n) { result.push_back(temp); return; }
    if (open < n) {
        temp[open + close] = '(';
        backtrack(open+1, close, n, result, temp);
    }
    if (close < open) {
        temp[open + close] = ')';
        backtrack(open, close+1, n, result, temp);
    }
}

vector<string> generateParenthesis(int n) {
    vector<string> result;
    string temp(2 * n, ' ');
    backtrack(0, 0, n, result, temp);
    return result;
}

int main() {
    ios::sync_with_stdio(false);
    cout.tie(nullptr);
    vector<string> r = generateParenthesis(3);
    for (int i = 0; i < r.size(); i++)
        cout << r[i] << endl;
    return 0;
}
