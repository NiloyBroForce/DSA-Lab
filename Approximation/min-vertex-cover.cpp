#include<bits/stdc++.h>

using namespace std;
vector<pair<int, int>> Edges;
int V, E;

vector<int> minvertexcover(){

vector<bool>visited(V,false);

vector<int>res;

for(auto [u,v]:Edges){
    if(!visited[u] and !visited[v]){
        visited[u]=true;
        visited[v] = true;
        res.push_back(u);
        res.push_back(v);
    }
}
return res;
}

int main(){
    cout<<"Start: ";
    cin>>V>>E;

    Edges.resize(E);

    for(int i=0;i<E;i++){
        cin >> Edges[i].first >> Edges[i].second;
    }
    vector<int> cover=minvertexcover();

    cout<<cover.size()<<endl;

    for(int i=0;i<cover.size();i++){
        cout<<cover[i]<<" ";
    }
}
/*
7 6
0 1
0 2
1 3
3 4
4 5
5 6
*/
