#include <iostream>
#include <algorithm>
#include <vector>
#include <queue>

using namespace std;

class DetectSquares {
public:
    struct XY {
        int x, y;
    };

    // dots[y][x] = dot number
    unordered_map<int, unordered_map<int, int>> dots;
    int ox, oy, n_com, n_ul, n_ur, n_ll, n_lr, len;
    XY com, ul, ur, ll, lr;

    DetectSquares() {
        dots.clear();
    }

    void add(vector<int> point) {
        dots[point[1]][point[0]]++;
    }

    int count(vector<int> point) {
        int result = 0;
        ox = point[0]; oy = point[1];
        for (auto dot : dots[oy]) {
            if (ox == dot.first) continue;
            com.x = dot.first; com.y = oy;
            n_com = dots[com.y][com.x];
            len = abs(ox - com.x);

            ul.x = com.x, ul.y = oy + len;
            ur.x = ox, ur.y = ul.y;

            ll.x = com.x, ll.y = oy - len;
            lr.x = ox, lr.y = ll.y;

            n_ul = dots[ul.y][ul.x];
            n_ur = dots[ur.y][ur.x];
            n_ll = dots[ll.y][ll.x];
            n_lr = dots[lr.y][lr.x];

            result += n_com * ((n_ul * n_ur) + (n_ll * n_lr));
        }
        return result;
    }
};

int main(int argc, const char *argv[]) {
    Solution s;
}
