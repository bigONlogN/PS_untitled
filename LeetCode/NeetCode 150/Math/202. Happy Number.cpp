#include <algorithm>
#include <iostream>
#include <vector>
#include <unordered_map>
#include <__ostream/basic_ostream.h>

using namespace std;

class Solution {
public:
    int sumOfSquare(int n) {
        if (n < 10) return n * n;
        int fresult = 0, num;
        while (n) {
            num = n % 10;
            fresult += num * num;
            n /= 10;
        }
        return fresult;
    }

    bool dfs(unordered_map<int, bool>& visited, int n) {
        if (n == 1) return true;
        if (visited[n]) return false;
        visited[n] = true;
        int neighbor = sumOfSquare(n);
        return dfs(visited, neighbor);
    }

    bool isHappy(int n) {
        unordered_map<int, bool> visited;
        return dfs(visited, n);
    }
};

int main(int argc, const char * argv[]) {
    Solution s;

}