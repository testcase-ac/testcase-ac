#include <bits/stdc++.h>
using namespace std;
#define int long long
struct Edge {
    int u, v, w, cap, flow;
};
const int INF = 0x3f3f3f3f;
#define all(x) x.begin(), x.end()
struct MCMF {
    int n;
    vector<Edge> edges;
    vector<vector<int>> adj;
    vector<int> par, dist, inque;
    MCMF(int _n) {
        n = _n;
        adj.resize(n+1);
        par.resize(n+1);
        dist.resize(n+1);
        inque.resize(n+1);
    }
    void addedge(int u, int v, int cap, int w) {
        adj[u].push_back(edges.size());
        edges.push_back({u, v, w, cap, 0});
        adj[v].push_back(edges.size());
        edges.push_back({v, u, -w, cap, cap});
    }
    void spfa(int src) {
        fill(all(par), -1);
        fill(all(dist), INF);
        fill(all(inque), 0);
        dist[src] = 0;
        queue<int> que({src});
        while(que.size()) {
            int q = que.front();
            que.pop();
            inque[q] = 0;
            for(int i: adj[q]) {
                Edge &e = edges[i];
                if(e.flow < e.cap && dist[e.v] > dist[e.u] + e.w) {
                    dist[e.v] = dist[e.u] + e.w;
                    par[e.v] = i;
                    if(!inque[e.v]) {
                        inque[e.v] = 1;
                        que.push(e.v);
                    }
                }
            }
        }
    }

    pair<int, int> solve(int src, int sink) {
        int mc = 0, mf = 0;
        while(1) {
            spfa(src);
            if(par[sink] == -1) 
                return {mc, mf};
            int flow = INF, c = sink;
            while(c != src) {
                Edge &e = edges[par[c]];
                flow = min(flow, e.cap-e.flow);
                c = e.u;
            }
            c = sink;
            while(c != src) {
                Edge &e = edges[par[c]], &ie = edges[par[c] ^1];
                e.flow += flow;
                ie.flow -= flow;
                c = e.u;
            }
            mf += flow;
            mc += dist[sink] * flow;
        }
    }
};
struct vacation {
    int d, r, rp;
    vector<int> flow_i;
};
int32_t main() {
    cin.tie(0)->sync_with_stdio(0);
    int M, N, P, PP;
    cin >> M >> N >> P >> PP;
    vector<pair<int, int>> Q(N);
    for(auto &[a, b]: Q) {
        cin >> a >> b;
    }
    vector<vector<vacation>> arr(M);
    vector<pair<int, int>> rng(M);
    int totcnt = 0;
    for(int i=0; i<M; i++) {
        int t;
        cin >> t;
        totcnt += t;
        arr[i].resize(t);
        for(auto &[a, b, c, _]: arr[i]) {
            cin >> a >> b >> c;
        }
    }
    int src = M + N + totcnt, snk = src + 1;
    MCMF mcmf(snk+1);
    int demand = 0;
    for(int i=0; i<M; i++) {
        mcmf.addedge(src, i, P, -1);
        if(PP > P)
            mcmf.addedge(src, i, PP - P, 0);
        demand += P;
    }
    for(int i=0; i<N; i++) {
        auto [q, qq] = Q[i];
        mcmf.addedge(M+i, snk, q, -1);
        if(qq > q)
            mcmf.addedge(M+i, snk, qq - q, 0); // E1
        demand += q;
    }
    int idx = M+N;
    for(int i=0; i<M; i++) {
        int ptr = 0;
        for(int d=1; d<=N; d++) {
            if(ptr < arr[i].size()) {
                // use unchecked vac, possibly
                if(arr[i][ptr].r == d) {
                    int total_day = arr[i][ptr].rp - arr[i][ptr].r + 1;
                    mcmf.addedge(i, idx, total_day - arr[i][ptr].d, 0);
                    for(int j=M+arr[i][ptr].r-1; j<M+arr[i][ptr].rp; j++) {
                        arr[i][ptr].flow_i.push_back(mcmf.edges.size());
                        mcmf.addedge(idx, j, 1, 0);
                    }
                    d = arr[i][ptr].rp;
                    idx++;
                    ptr++;
                } else {
                    mcmf.addedge(i, M+d-1, 1, -1); // E2
                    demand++;
                }
            } else {
                // all vac is seen
                mcmf.addedge(i, M+d-1, 1, -1); // E2
                demand++;
            }
        }
        assert(ptr == arr[i].size());
    }
    auto [mc, mf] = mcmf.solve(src, snk);
    if(mc != -demand) {
        return !(cout << -1);
    }
    cout << "1\n";
    for(int i=0; i<M; i++) {
        vector<int> ans;
        for(vacation &v: arr[i]) {
            int flowsum = 0;
            for(int x=v.r; x<=v.rp; x++) {
                flowsum += mcmf.edges[v.flow_i[x-v.r]].flow;
                if(mcmf.edges[v.flow_i[x-v.r]].flow == 0) {
                    ans.push_back(x);
                }
            }
        }
        cout << ans.size() << ' ';
        for(int t: ans) {
            cout << t << ' ';
        }
        cout << '\n';
    }
}
