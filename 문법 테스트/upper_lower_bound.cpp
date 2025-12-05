#include <iostream>
#include <algorithm>
#include <vector>
using namespace std;

// https://chanhuiseok.github.io/posts/algo-55/ // bound 연산은 오름차순일 때
int main() {
    vector<int> arr = { 1,3,5,5,5,8,8,10,10,11,13 };
    cout << "arr 사이즈: " << arr.size() << '\n';
    cout << "arr.end()는 마지막 원소 다음: " << arr.end() - arr.begin() << '\n';
    cout << "5의 갯수 : " << upper_bound(arr.begin(), arr.end(), 5) - lower_bound(arr.begin(), arr.end(), 5) << '\n';
    cout << "없는 것의 lower_bound(같거나 큰 첫) 인덱스: " << lower_bound(arr.begin(), arr.end(), 99) - arr.begin() << '\n';
    cout << "없는 것의 upper_bound(초과하는 첫) 인덱스: " << upper_bound(arr.begin(), arr.end(), 99) - arr.begin() << '\n';
    return 0;
}
