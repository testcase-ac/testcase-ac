#include<stdio.h>
#include<vector>
#include<queue>
using namespace std;

const int INF=10000000;

int main(){
	while(1){
		int n, m;
		scanf("%d %d", &n, &m);
		if(n==0&&m==0) return 0;
		else{
			int graph[501][501];
			bool visit[501];
			int D[501];
			vector<int> road[501];
			priority_queue<pair<int, int>, vector<pair<int, int>>, greater<pair<int, int>>> pq;
			for(int i=0;i<n;++i){
				D[i]=INF;
                visit[i]=false;
                road[i].clear();
				for(int j=0;j<n;++j){
					graph[i][j]=INF;
				}
			}
			int s, d;
			scanf("%d %d", &s, &d);
			for(int i=0;i<m;++i){
				int u, v, p;
				scanf("%d %d %d", &u, &v, &p);
				graph[u][v]=p;
			}
			D[s]=0;
			pq.push(make_pair(0, s));
			while(!pq.empty()){
				int dist=pq.top().first;
				int cur=pq.top().second;
				pq.pop();
				for(int i=0;i<n;++i){
					if(graph[cur][i]!=INF&&D[i]>dist+graph[cur][i]){
						D[i]=dist+graph[cur][i];
						road[i].clear();
						road[i].push_back(cur);
						pq.push(make_pair(dist+graph[cur][i], i));
					}
					else if(graph[cur][i]!=INF&&D[i]==dist+graph[cur][i]){
						road[i].push_back(cur);
					}
				}
			}
			queue<int> q;
			q.push(d);
			visit[d]=true;
			while(!q.empty()){
				int now=q.front();
				q.pop();
				for(int nxt: road[now]){
					graph[nxt][now]=INF;
					if(!visit[nxt]){
						q.push(nxt);
						visit[nxt]=true;
					}
				}
			}
			pq.push(make_pair(0, s));
			for(int i=0;i<n;++i){
				D[i]=INF;
			}
			D[s]=0;
			while(!pq.empty()){
				int dist=pq.top().first;
				int cur=pq.top().second;
				pq.pop();
				for(int i=0;i<n;++i){
					if(graph[cur][i]!=INF&&D[i]>dist+graph[cur][i]){
						D[i]=dist+graph[cur][i];
						pq.push(make_pair(D[i], i));
					}
				}
			}
			if(D[d]>=INF||D[d]<0){
				printf("%d\n", -1);
			}
			else{
				printf("%d\n", D[d]);
			}
			for(int i=0;i<n;++i){
				visit[i]=false;
				D[i]=INF;
				road[i].clear();
				for(int j=0;j<n;++j){
					graph[i][j]=INF;
				}
			}
			while(!pq.empty()){
				pq.pop();
			}
			while(!q.empty()){
				q.pop();
			}
		}
	}
	return 0;
}
