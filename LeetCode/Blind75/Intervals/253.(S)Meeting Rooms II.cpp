#include <iostream>
#include <set>
#include <climits>
using namespace std;

class Solution {
public:
    int minMeetingRooms(vector<vector<int>>& intervals) {
        vector<int> time_room(1000001, 0);
        set<int> valid_time;
        int startTime, endTime, roomChange = 0, maxRooms = 0;
        for (auto interval : intervals) {
            startTime = interval[0];
            endTime = interval[1];
            valid_time.insert(startTime);
            valid_time.insert(endTime);
            time_room[startTime]++;
            time_room[endTime]--;
        }
        for (auto t : valid_time) {
            roomChange += time_room[t];
            maxRooms = max(maxRooms, roomChange);
        }
        return maxRooms;
    }
};

int main() {
    return 0;
}