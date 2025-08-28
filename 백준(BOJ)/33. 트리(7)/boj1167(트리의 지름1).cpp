#include <iostream>
#include <vector>
#include <queue>
#include <algorithm>
#include <cstring>
using namespace std;

bool vst[100001] = { false };

vector<pair<int, int>> adj[100001];
int distanc[100001] = {0};
int V, idx, next_, dist, dia1, dia2, max_dist = -1;

void dfs(int node)
{
    vst[node] = true;

    for (int i = 0; i < adj[node].size(); i++)
        if (vst[adj[node][i].first] == false)
        {
            distanc[adj[node][i].first] = distanc[node] + adj[node][i].second;
            dfs(adj[node][i].first);
        }
}

void bfs(int node)
{
    int now;
    queue<int> q;

    q.push(node);
    vst[node] = true;

    while (!q.empty())
    {
        now = q.front();
        q.pop();

        for (int i = 0; i < adj[now].size(); i++)
        {
            if (vst[adj[now][i].first] == false)
            {
                distanc[adj[now][i].first] = distanc[now] + adj[now][i].second;

                vst[adj[now][i].first] = true;
                q.push(adj[now][i].first);
            }
        }
    }
}


int main()
{
    ios::sync_with_stdio(false);
    cin.tie(NULL);

    cin >> V;

    for (int i = 0; i < V; i++)
    {
        cin >> idx;
        cin >> next_;

        while (next_ != -1)
        {
            cin >> dist;

            adj[idx].push_back({ next_ , dist });
            adj[next_].push_back({ idx , dist });

            cin >> next_;
        }
    }

    dfs(1);

    for (int i = 1; i <= V; i++)
    {
        if (distanc[i] > max_dist)
        {
            max_dist = distanc[i];
            dia1 = i;
        }
    }

    /*for (int i = 0; i < 100001; i++)
    {
        vst[i] = false;
        distanc[i] = 0;
    }*/
    memset(vst, false, sizeof(bool)*(V+1));
    memset(distanc, 0, sizeof(int)*(V+1));

    bfs(dia1);

    for (int i = 1; i <= V; i++)
    {
        if (distanc[i] > max_dist)
        {
            max_dist = distanc[i];
            //dia2 = i;
        }
    }

    cout << max_dist << '\n';

    return 0;
}