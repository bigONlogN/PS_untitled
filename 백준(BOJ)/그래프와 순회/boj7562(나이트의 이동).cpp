#include<iostream>
#include<queue>
using namespace std;

struct Coord {
    int x, y;
};

struct Elem {
    Coord c;
    int depth;
};

int T, I, u, v, newX, newY, knight_move;
Coord dir[8] = {
    { -2, -1 }, { -2, 1 }, { -1, -2 }, { -1, 2 },
    { 2, -1 }, { 2, 1 }, { 1, -2 }, { 1, 2 }
};
Coord start, target;

inline int fast_input() {
    int x = 0, c = getchar_unlocked(), neg = 0;
    while ((c < '0' || c > '9') && c != '-') c = getchar_unlocked();
    if (c == '-') neg = 1, c = getchar_unlocked();
    while (c >= '0' && c <= '9') {
        x = x * 10 + (c - '0');
        c = getchar_unlocked();
    }
    return neg ? -x : x;
}

void bfs(const Elem& n, vector<vector<bool>>& vst) {
    queue<Elem> q;
    q.push(n);
    vst[n.c.x][n.c.y] = true;

    while (!q.empty()) {
        Elem q_e = q.front();
        q.pop();
        for (int i = 0; i < 8; i++) {
            Elem newElem = { {q_e.c.x + dir[i].x, q_e.c.y + dir[i].y }, q_e.depth + 1 };
            if (0 <= newElem.c.x && newElem.c.x < I && 0 <= newElem.c.y && newElem.c.y < I && !vst[newElem.c.x][newElem.c.y]) {
                if (newElem.c.x == target.x && newElem.c.y == target.y) {
                    knight_move = newElem.depth;
                    return;
                }
                q.push(newElem);
                vst[newElem.c.x][newElem.c.y] = true;
            }
        }
    }
}

int main() {
    ios::sync_with_stdio(false);
    cout.tie(nullptr);

    T = fast_input();
    while (T--) {
        knight_move = 0;
        I = fast_input();
        u = fast_input();
        v = fast_input();
        start.x = u; start.y = v;
        u = fast_input();
        v = fast_input();
        target.x = u; target.y = v;
        vector<vector<bool>> vst(I, vector<bool>(I, false));
        bfs({ start, 0 }, vst);
        cout << knight_move << '\n';
    }
    return 0;
}
