#define TESTING
#include "main.cpp"
#include <cassert>
int main(){
    for(bool bfs:{false,true}){
        vector<IDs> d(N,IDs(N,INF));
        for(int i=0;i<N;i++) d[i][i]=0;
        for(auto [u,v,w]:edges) d[u][v]=d[v][u]=bfs?1:w;
        // Independent Floyd-Warshall reference.
        for(int k=0;k<N;k++) for(int i=0;i<N;i++) for(int j=0;j<N;j++)
            d[i][j]=min(d[i][j],d[i][k]+d[k][j]);
        for(int i=0;i<N;i++){
            auto r=campus.routes(i,bfs);
            for(int j=0;j<N;j++){
                auto p=r.path(j);
                assert(p.front()==i && p.back()==j);
                assert((bfs?int(p.size())-1:r.dist[j])==d[i][j]);
            }
        }
    }
    assert(campus.search("hall",false,0).size()==3);
    assert(campus.search("ENG",true,0)==IDs{7});
    assert(campus.search("",true,3)==IDs({9,6}));
    auto a=campus.search("",false,0);
    auto d=campus.routes(0).dist;
    insertionSort(a,d);
    for(int i=1;i<N;i++) assert(d[a[i-1]]<=d[a[i]]);
    mergeSort(a);
    assert(a==campus.names);
    assert(page("route=1").find("600 m · 2 paths")!=string::npos);
    assert(page("pick=1").find("140 m · 1 path")!=string::npos);
    assert(page("q=hall").find("3 results")!=string::npos);
    auto bfs=campus.routes(0,true,true);
    assert(bfs.trace.size()==places.size());
    assert(bfs.trace.front().second==IDs({1,5}));
    assert(bfs.trace.back().second.empty());
    assert(page("from=7&to=7").find("Already at your destination")!=string::npos);
    assert(page("route=1").find("Queue after expansion")!=string::npos);
    assert(page("q=ENG&method=1").find("1 result")!=string::npos);
    for(int start=0;start<N;++start){
        auto route=campus.routes(start,false,true);
        int last=0;
        for(auto step:route.trace){assert(route.dist[step.first]>=last);last=route.dist[step.first];}
    }
    cout<<"All checks passed\n";
}
