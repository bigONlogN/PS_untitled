#include <iostream>
#include <string>
#include <algorithm>
#include <unordered_set>
#include <vector>
#include <queue>

using namespace std;

inline void bfs(vector<string>& wordList, unordered_map<string, vector<short>>& node, vector<bool>& visited, short cur, const short end_i, short depth, short& result) {
    queue<short> q;
    q.push(cur);
    visited[cur] = true;
    short qsize;
    while (!q.empty()) {
        qsize = q.size();
        depth++;
        for (int i = 0; i < qsize; i++) {
            cur = q.front(); q.pop();
            if (cur == end_i) {
                result = min(result, depth);
                return;
            }
            string& word = wordList[cur];
            for (int i=0; i < word.length(); i++) {
                char tmp = word[i];
                word[i] = '*';
                for (auto next : node[word]) {
                    if (!visited[next]) {
                        q.push(next);
                        visited[next] = true;
                    }
                }
                word[i] = tmp;
            }
        }
    }
}

inline int ladderLength(string beginWord, string endWord, vector<string>& wordList) {
    wordList.push_back(beginWord);
    int ws = beginWord.length(), ls = wordList.size(), end_i = -1;
    short result = 5100;
    vector<bool> visited(ls, false);
    unordered_map<string, vector<short>> node;
    for (int i = 0; i < ls; i++) {
        if (wordList[i] == endWord) end_i = i;
        string& wildcard = wordList[i];
        for (int j = 0; j < ws; j++) {
            char tmp = wildcard[j];
            wildcard[j] = '*';
            if (!node.count(wildcard)) node.insert({wildcard, { (short)i }});
            else node[wildcard].push_back(i);
            wildcard[j] = tmp;
        }
    }
    if (end_i != -1)
        bfs(wordList, node, visited, ls-1, end_i, 0, result);
    return result == 5100 ? 0 : result;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr); cout.tie(nullptr);
    return 0;
}
