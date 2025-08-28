#include<iostream>
#include<cstdio>
#include<vector>
#include<queue>

using namespace std;

vector<int> adj[100001];
int parent[100001] = { 0 };

bool vst[100001] = { false };
bool vst2[100001] = { false };

void dfs(int node)
{
    vst[node] = true;

    for (int i = 0; i < adj[node].size(); i++)
    {
        if (vst[adj[node][i]] == false)
        {
            dfs(adj[node][i]);
            parent[adj[node][i]] = node;
        }
    }
}

void bfs(int node)
{
    int now;
    queue<int> q;

    q.push(node);
    vst2[node] = true;

    while (!q.empty())
    {
        now = q.front();
        q.pop();

        for (int i = 0; i < adj[now].size(); i++)
        {
            if (vst2[adj[now][i]] == false)
            {
                parent[adj[now][i]] = now;

                vst2[adj[now][i]] = true;
                q.push(adj[now][i]);
            }
        }
    }
}

int main()
{
    ios::sync_with_stdio(false);
    cin.tie(NULL);

    int N, v1, v2;
    cin >> N;

    for (int i = 0; i < N-1; i++)
    {
        cin >> v1 >> v2;
        adj[v1].push_back(v2);
        adj[v2].push_back(v1);
    }

    dfs(1);
    //bfs(1);

    for (int i = 2; i <= N; i++)
        printf("%d\n", parent[i]);
    //cout << parent[i] << '\n';

    return 0;
}