#include<bits/stdc++.h>
using namespace std;

int INF = 1e9;

void bellman(int n, vector<vector<pair<int,int>>>& adj, int src, vector<int>& dist){
    dist.assign(n, INF);
    dist[src] = 0;

    for(int iter=0;iter<n-1;iter++){
        for(int u=0;u<n;u++){
            for(auto [v, wt]: adj[u]){
                if(dist[u] + wt < dist[v]){
                    dist[v] = dist[u] + wt;
                }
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

    for(int i=0;i<n;i++){
        vector<int> dist;
        bellman(n, adj, i, dist);
        cout << "Router " << i << " distance vector " << endl;

        for(int j=0;j<n;j++){
            cout << "Router " << j << ": " <<  dist[j] << endl;
        }
    }
}