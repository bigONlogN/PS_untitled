#include<cstdio>
#include<string>

using namespace std;

int N, M;
string temp;

void restore_dfs(string& _temp, int idx) {
    if (idx == M) {
        printf("%s\n", _temp.c_str());
        return;
    }

    for (int i=0; i < N; i++) {
        if (idx == 0 || (_temp[(idx-1) * 2] - '1' <= i) ) {
            _temp[idx * 2] = '1' + i;
            restore_dfs(_temp, idx+1);
        }
    }
    return;
}

int main() {
    scanf("%d%d", &N, &M);
    temp.assign(2 * M - 1, ' ');
    restore_dfs(temp, 0);
    return 0;
}
