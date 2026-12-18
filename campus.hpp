#pragma once
#include <algorithm>
#include <array>
#include <cctype>
#include <iostream>
#include <memory>
#include <numeric>
#include <sstream>
#include <vector>
using namespace std;

struct Place { string name, type; int x,y; };
const vector<Place> places={
 {"Main Gate","Services",100,460},{"Registrar","Services",100,300},
 {"Health Center","Services",100,135},{"Science Lab","Academic",300,80},
 {"Central Library","Academic",300,240},{"Student Cafe","Dining",300,415},
 {"West Hall","Housing",500,475},{"Engineering","Academic",500,300},
 {"Lecture Hall","Academic",500,105},{"East Hall","Housing",700,430},
 {"Sports Center","Recreation",700,250},{"Food Court","Dining",700,80}};
const vector<string> types={"All","Academic","Dining","Housing","Recreation","Services"};
const vector<array<int,3>> edges={
 {0,1,140},{0,5,175},{1,2,155},{1,4,170},{2,3,185},
 {3,4,145},{3,8,170},{4,5,155},{4,7,180},{5,6,165},
 {6,7,150},{6,9,190},{7,8,175},{7,10,160},{8,11,175},
 {9,10,150},{10,11,145},{1,7,460}};
using IDs=vector<int>;
const int N=places.size(), INF=100000000;
string lower(string s){
    for(char& ch:s) ch=tolower((unsigned char)ch);
    return s;
}
string key(int i){return lower(places[i].name);}

// Singly linked nodes own their successors. Tail is a non-owning pointer.
struct Node {int id; unique_ptr<Node> next; explicit Node(int x):id(x){}};
class List {
    unique_ptr<Node> head;
    Node* tail=nullptr;
public:
    bool empty() const {return !head;}
    void prepend(int x){
        auto n=make_unique<Node>(x);
        if(!head) tail=n.get();
        n->next=move(head);
        head=move(n);
    }
    void append(int x){
        auto n=make_unique<Node>(x);
        Node* last=n.get();
        if(tail) tail->next=move(n);
        else head=move(n);
        tail=last;
    }
    int take(){
        if(!head) throw underflow_error("Empty list");
        auto old=move(head);
        head=move(old->next);
        if(!head) tail=nullptr;
        return old->id;
    }
    IDs values() const {
        IDs out;
        for(auto p=head.get();p;p=p->next.get()) out.push_back(p->id);
        return out;
    }
};
struct Stack {
    List data;
    void push(int x){data.prepend(x);}
    int pop(){return data.take();}
};
struct Queue {
    List data;
    void enqueue(int x){data.append(x);}
    int dequeue(){return data.take();}
};

void mergeSort(IDs& a){
    if(a.size()<2) return;
    auto mid=a.begin()+a.size()/2;
    IDs left(a.begin(),mid),right(mid,a.end());
    mergeSort(left); mergeSort(right);
    size_t i=0,j=0;
    for(int& x:a){
        if(j==right.size() || (i<left.size() && key(left[i])<=key(right[j])))
            x=left[i++];
        else x=right[j++];
    }
}
void insertionSort(IDs& a,const IDs& dist){
    for(int i=1;i<(int)a.size();++i){
        int item=a[i],j=i;
        while(j && dist[a[j-1]]>dist[item]){
            a[j]=a[j-1]; --j;
        }
        a[j]=item;
    }
}
struct Tree {
    int id;
    unique_ptr<Tree> left,right;
    Tree(const IDs& a,int lo,int hi){
        int mid=(lo+hi)/2;
        id=a[mid];
        if(lo<mid) left=make_unique<Tree>(a,lo,mid);
        if(mid+1<hi) right=make_unique<Tree>(a,mid+1,hi);
    }
    void browse(IDs& out) const {
        if(left) left->browse(out);
        out.push_back(id);
        if(right) right->browse(out);
    }
};
struct Routes {
    vector<pair<int,IDs>> trace; // expanded vertex and remaining FIFO frontier
    IDs dist=IDs(N,INF),parent=IDs(N,-1);
    IDs path(int end) const {
        if(dist[end]==INF) return {};
        Stack reverse;
        for(int v=end;v!=-1;v=parent[v]) reverse.push(v);
        List walk;
        while(!reverse.data.empty()) walk.append(reverse.pop());
        return walk.values();
    }
};
struct Campus {
    vector<vector<pair<int,int>>> graph;
    IDs names;
    unique_ptr<Tree> tree;
    Campus():graph(N),names(N){
        for(auto [u,v,w]:edges){
            graph[u].push_back({v,w});
            graph[v].push_back({u,w});
        }
        iota(names.begin(),names.end(),0);
        mergeSort(names);
        tree=make_unique<Tree>(names,0,N);
    }
    IDs search(string q,bool binary,int category) const {
        q=lower(q);
        IDs out;
        if(q.empty()) tree->browse(out);
        else if(binary){
            // Lower bound on the sorted name index, then gather matching prefixes.
            int l=0,r=N;
            while(l<r){
                int m=(l+r)/2;
                if(key(names[m])<q) l=m+1;
                else r=m;
            }
            while(l<N && key(names[l]).find(q)==0) out.push_back(names[l++]);
        } else {
            for(int i=0;i<N;++i)
                if(key(i).find(q)!=string::npos || lower(places[i].type).find(q)!=string::npos)
                    out.push_back(i);
        }
        IDs hits;
        for(int i:out) if(!category || places[i].type==types[category]) hits.push_back(i);
        return hits;
    }
    Routes routes(int start,bool bfs=false,bool record=false) const {
        Routes r;
        r.dist[start]=0;
        if(bfs){
            Queue q;
            q.enqueue(start);
            while(!q.data.empty()){
                int u=q.dequeue();
                for(auto [v,w]:graph[u]) if(r.dist[v]==INF){
                    r.parent[v]=u;
                    r.dist[v]=r.dist[u]+w;
                    q.enqueue(v);
                }
                if(record) r.trace.emplace_back(u,q.data.values());
            }
        } else {
            // Dijkstra: finalize the closest unvisited vertex, then relax its edges.
            vector<bool> done(N);
            for(int step=0;step<N;++step){
                int u=-1;
                for(int i=0;i<N;++i)
                    if(!done[i] && (u==-1 || r.dist[i]<r.dist[u])) u=i;
                if(u==-1 || r.dist[u]==INF) break;
                done[u]=true;
                if(record) r.trace.emplace_back(u,IDs{});
                for(auto [v,w]:graph[u]) if(r.dist[u]+w<r.dist[v]){
                    r.dist[v]=r.dist[u]+w;
                    r.parent[v]=u;
                }
            }
        }
        return r;
    }
};
const Campus campus;
