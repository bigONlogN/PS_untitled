// 자릿수 digit index에 따라 번호 7, 9가 들어온 자리만 0~3(4개)까지 허용
// 나머지 번호는 0~2(3개)까지 허용

// 자릿수(digit)이 인덱스로 다차면,
// 번호 to 알파벳 매핑할 char 배열 -> init[2] = 'a', init[3] = 'd', ...
#include <iostream>
#include <string>
using namespace std;

char start_char[10] = { ' ', ' ', 'a', 'd', 'g', 'j', 'm', 'p', 't', 'w' };

void backtrack(vector<string>& result, const string& digits, vector<int>& output, int idx) {
    if (idx == digits.size()) {
        string temp = "";
        for (int i = 0; i < idx; i++)
            temp += start_char[digits[i] - '0'] + output[i];
        result.push_back(temp);
        return;
    }

    int max_in_button;
    if (digits[idx] == '7' || digits[idx] == '9') max_in_button = 4;
    else max_in_button = 3;

    for (int num = 0; num < max_in_button; num++) {
        output[idx] = num;
        backtrack(result, digits, output, idx + 1);
    }
}

vector<string> letterCombinations(string digits) {
    int size = digits.size();
    vector<string> result;
    vector<int> output(size, 0);
    if (digits.size()) backtrack(result, digits, output, 0);
    return result;
}

int main() {
    ios::sync_with_stdio(false);
    cout.tie(nullptr);

    string input = "789";
    vector<string> result = letterCombinations(input);
    for (int i = 0; i < result.size(); i++) cout << i+1 << ": " << result[i] << ", ";
    return 0;
}
