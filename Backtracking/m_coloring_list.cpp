#include<bits/stdc++.h>
using namespace std;

int n,m,e;
vector<vector<int>>adj;
vector<int>sol;

bool isSafe(int v,int color){
    for(int nei:adj[v]){
        if(sol[nei]==color)return false;
    }
    return true;
}

void m_coloring(int v){
    if(v==n){
        static int res=1;
        cout<<"Result "<<res++<<endl;

        for(int i=0;i<n;i++){
            cout<<sol[i]<<" ";
        }
        cout<<endl;
        return;
    }
    for(int c=1;c<=m;c++){
        if(isSafe(v,c)){
            sol[v]=c;
            m_coloring(v+1);
            sol[v] = 0;
        }
    }

}
int main(){
    cout << "Enter number of vertices: ";
    cin >> n;

    cout << "Enter number of colors: ";
    cin >> m;
    cout << "Enter number of edges: ";
    cin >> e;

    adj.resize(n);
    sol.resize(n,0);

    for(int i=0;i<e;i++){
        int u,v;
        cin>>u>>v;
        adj[u].push_back(v);
        adj[v].push_back(u);

    }
    m_coloring(0);

}
/*
3 3 3
0 1
1 2
2 0
*/