#include<iostream>
#include<vector>
#include<queue>
#include<algorithm>
using namespace std;

int N, M, n1, n2;
vector<int> adj[100001];
int p[100001][18]; // [현재정점][2^18번째 조상]
int vtx_rank[100001]; // idx -> vtx, value -> rank

bool vst[100001];

void rank_bfs(int st)
{
    int n_vtx;
    queue<int> q;
    q.push(st);
    vst[st] = true;
    vtx_rank[st] = 0;

    while (!q.empty())
    {
        st = q.front();
        q.pop();

        for (int i = 0; i < adj[st].size(); i++)
        {
            n_vtx = adj[st][i];

            if (vst[n_vtx] == false)
            {
                //
                vtx_rank[n_vtx] = vtx_rank[st] + 1; // 랭크 입력
                p[n_vtx][0] = st; // 2^0(1)번째 조상 입력

                vst[n_vtx] = true;
                q.push(n_vtx);
            }
        }
    }
}

int lca(int n1, int n2)
{
    if (vtx_rank[n1] > vtx_rank[n2])
        swap(n1, n2);

    for (int pow = 17; pow >= 0; pow--)
    {
        if (vtx_rank[n2] - vtx_rank[n1] >= (1 << pow))
            n2 = p[n2][pow];

        if (vtx_rank[n2] == vtx_rank[n1])
        {
            if (n1 == n2)
                return n1;
            break;
        }
    }

    for (int pow = 17; pow >= 0; pow--)
    {
        if (p[n1][pow] != p[n2][pow])
        {
            n1 = p[n1][pow];
            n2 = p[n2][pow];
        }

        if (p[n1][0] == p[n2][0])
            return p[n1][0];
    }
}

int main()
{
    ios::sync_with_stdio(false);
    cin.tie(NULL);

    cin >> N;
    for (int i = 1; i < N; i++)
    {
        cin >> n1 >> n2;
        adj[n1].push_back(n2);
        adj[n2].push_back(n1);
    }

    // 모든정점 랭크 및 1번째 조상 구하기
    rank_bfs(1);

    // p[all][0] already filled
    for (int pow = 1; pow < 18; pow++)
        for (int v = 2; v <= N; v++)
            p[v][pow] = p[ p[v][pow-1] ][pow - 1];

    //// 15번 vtx의 2^pow번째 조상 출력하기
    //for (int pow = 0; pow < 18; pow++)
    //	cout << p[15][pow] << ' ';
    //cout << '\n';

    cin >> M;
    for(int i = 0; i < M; i++)
    {
        cin >> n1 >> n2;
        cout << lca(n1, n2) << '\n';
    }

    return 0;
}