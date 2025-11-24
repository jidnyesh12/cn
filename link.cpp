#include<bits/stdc++.h>
using namespace std;

int INF = 1e9;

void dij(int n, vector<vector<pair<int,int>>> &adj, int src, vector<int>& dist, vector<int>& prev){

    dist.assign(n, INF);
    prev.assign(n, -1);

    dist[src] = 0;

    priority_queue<pair<int,int>, vector<pair<int,int>>, greater<pair<int,int>>> pq;
    pq.push({0, src});

    while(!pq.empty()){

        int cost = pq.top().first;
        int u = pq.top().second;
        pq.pop();

        if(cost != dist[u]) continue;

        for(auto [v, wt]: adj[u]){
            if(dist[u] + wt < dist[v]){
                dist[v] = dist[u] + wt;
                pq.push({dist[v], v});
                prev[v] = u;
            }
        }

    }

}

int main(){

    int n; 
    // cout << "Enter number of router: ";
    cin >> n;

    vector<vector<int>> cost(n, vector<int>(n));
    // cout << "Enter cost matrix: ";
    for(int i=0;i<n;i++){
        for(int j=0;j<n;j++){
            int h; cin >> h;
            if(h<0) cost[i][j] = INF;
            else cost[i][j] = h;
        }
    }

    vector<vector<pair<int,int>>> adj(n);

    for(int i=0;i<n;i++){
        for(int j=0;j<n;j++){
            if(cost[i][j] != INF && i!=j){
                adj[i].push_back({j, cost[i][j]});
            }
        }
    }

    for(int src = 0; src<n ; src++){
        vector<int> dist, prev;

        dij(n, adj, src, dist, prev);

        cout << "Router " << src << ": " << endl;


        for(int i=0;i<n;i++){
            cout << "Router " << i << ": " << dist[i] << endl;

            vector<int> path;
            int curr = i;
            while(curr!=-1){
                path.push_back(curr);
                if(curr==src) break;
                curr = prev[curr];
            }

            for(int i=0;i<path.size(); i++){
                cout << path[i] << " ";
            }
            cout << endl;

        }

        

        cout << endl;

    }

}