#include "design.hpp"
#include "campus.hpp"
#include <map>
#include <charconv>
#include <sys/socket.h>
#include <netinet/in.h>
#include <unistd.h>

int number(string s,int size,int fallback=0){
    int n;
    auto [end,ec]=from_chars(s.data(),s.data()+s.size(),n);
    return ec==errc() && end==s.data()+s.size() && n>=0 && n<size?n:fallback;
}
string readLine(string prompt){
    cout<<prompt<<flush;
    string s;
    if(!getline(cin,s)) exit(0);
    return s;
}
int ask(string prompt,int size){
    while(true){
        int i=number(readLine(prompt),size,-1);
        if(i>=0) return i;
        cout<<"Enter a listed number.\n";
    }
}
void terminal(){
    while(readLine("CampusPath | Enter to start, q to quit: ")!="q"){
        for(int i=0;i<N;i++) cout<<i<<"  "<<places[i].name<<'\n';
        int start=ask("Start ID: ",N);
        auto d=campus.routes(start);
        string q=readLine("Search (blank for all): ");
        bool binary=readLine("Binary prefix (b) or linear (Enter): ")=="b";
        for(size_t i=0;i<types.size();i++) cout<<i<<" "<<types[i]<<"  ";
        IDs hits=campus.search(q,binary,ask("\nCategory ID: ",types.size()));
        if(hits.empty()){cout<<"No matches\n"; continue;}
        if(readLine("Nearest (n) or alphabetical (Enter): ")=="n") insertionSort(hits,d.dist);
        else mergeSort(hits);
        for(int i:hits) cout<<i<<" "<<places[i].name<<"  "<<d.dist[i]<<" m\n";
        int dest;
        do dest=ask("Destination ID from results: ",N);
        while(find(hits.begin(),hits.end(),dest)==hits.end());
        for(bool bfs:{false,true}){
            auto r=campus.routes(start,bfs);
            cout<<(bfs?"BFS":"Dijkstra")<<"  "<<r.dist[dest]<<" m";
            for(int i:r.path(dest)) cout<<" > "<<places[i].name;
            cout<<'\n';
        }
    }
}
string decode(string s){
    string out;
    for(size_t i=0;i<s.size();++i){
        if(s[i]=='%' && i+2<s.size() && isxdigit((unsigned char)s[i+1]) && isxdigit((unsigned char)s[i+2])){
            out+=char(stoi(s.substr(i+1,2),nullptr,16)); i+=2;
        } else out+=s[i]=='+'?' ':s[i];
    }
    return out;
}
string escapeText(string s){
    string out;
    for(char ch:s){
        if(ch=='&') out+="&amp;";
        else if(ch=='<') out+="&lt;";
        else if(ch=='>') out+="&gt;";
        else if(ch=='"') out+="&quot;";
        else out+=ch;
    }
    return out;
}
string page(string query){
    map<string,string> args;
    istringstream input(query);
    string part;
    while(getline(input,part,'&')){
        auto pos=part.find('=');
        if(pos!=string::npos) args[part.substr(0,pos)]=decode(part.substr(pos+1));
    }
    int a=number(args["from"],N),b=number(args["pick"],N,number(args["to"],N,7));
    int mode=number(args["route"],2),binary=number(args["method"],2);
    int cat=number(args["category"],types.size()),nearby=number(args["order"],2);
    auto shortest=campus.routes(a,false,true),fewest=campus.routes(a,true,true); const auto& r=mode?fewest:shortest;
    auto walk=r.path(b),hits=campus.search(args["q"],binary,cat);
    if(nearby) insertionSort(hits,shortest.dist); else mergeSort(hits);
    ostringstream o;
    o<<design<<"<input aria-label='Search facilities' placeholder='Search facilities…' name=q maxlength=80 value=\""<<escapeText(args["q"])<<"\">";
    auto select=[&](string field,vector<string> options,int current){
        o<<"<select aria-label='"<<field<<"' name="<<field<<">";
        for(int i=0;i<(int)options.size();i++)
            o<<"<option value="<<i<<(i==current?" selected":"")<<">"<<options[i]<<"</option>";
        o<<"</select>";
    };
    select("method",{"Linear · name or category","Binary · name prefix"},binary);
    o<<"<div class=row>";
    select("category",types,cat);
    select("order",{"A–Z","Nearest"},nearby);
    o<<"</div><button class=primary>Search facilities</button><div class=between><b>"<<hits.size()<<(hits.size()==1?" result":" results")<<"</b><small>Shortest walk</small></div>";
    string colors[]={"","#384fc2","#b55312","#7140b0","#006d71","#08724e"};
    string symbols[]={"","M2 9L12 4L22 9L12 14Z M6 11V17Q12 21 18 17V11 M22 9V16",
        "M4 3V9Q7 13 10 9V3M7 3V21M18 3Q13 7 15 14H18V21Z",
        "M3 11L12 3L21 11V21H15V14H9V21H3Z",
        "M2 12A10 10 0 1 0 22 12A10 10 0 1 0 2 12M2 12H22M12 2V22M5 5Q12 12 5 19M19 5Q12 12 19 19",
        "M9 3H15V9H21V15H15V21H9V15H3V9H9Z"};
    for(int i:hits){
        int k=find(types.begin(),types.end(),places[i].type)-types.begin();
        o<<"<button class='hit "<<(i==b?"active":"")<<"' name=pick value="<<i<<"><svg class=icon viewBox='0 0 24 24' style='background:"<<colors[k]<<"' fill=none stroke=white stroke-width='1.8' stroke-linejoin='round'><path d='"<<symbols[k]<<"'/></svg><div>"<<places[i].name<<"<span>"<<places[i].type<<"</span></div><small>"<<shortest.dist[i]<<" m</small></button>";
    }
    if(hits.empty()) o<<"<p>Try another name or select All. Binary search matches the beginning of a name.</p>";
    o<<"</aside><main><section><div class=between><h1>Plan your walk</h1><small>North Campus · Demo</small></div><div class=row><label>Starting point";
    vector<string> names;
    for(auto& p:places) names.push_back(p.name);
    select("from",names,a);
    o<<"</label><button class=swap type=button aria-label='Swap endpoints' onclick='swapEnds()'>⇄</button><label>Destination";
    select("to",names,b);
    o<<"</label><button class=primary style='margin-top:24px'>Navigate</button></div><input type=hidden name=route value="<<mode<<"><div class=stats>";
    for(int j:{0,1}){
        auto& option=j?fewest:shortest;
        auto count=option.path(b).size()-1;
        o<<"<button type=button class='"<<(j==mode?"active":"")<<"' onclick='choose("<<j<<")'>"<<(j?"BFS · Fewest paths":"Dijkstra · Shortest")<<"<b>"<<option.dist[b]<<" m · "<<count<<(count==1?" path":" paths")<<"</b><small>About "<<(option.dist[b]+79)/80<<" min at 80 m/min</small></button>";
    }
    o<<"</div></section><section class=map><div class=between><h2>Campus map</h2><small>Walkways in meters · Select a destination</small></div><div class=viewport><svg viewBox='0 0 800 550' aria-label='Campus graph'>";
    o<<R"SVG(<defs><pattern id="grid" width="28" height="28" patternUnits="userSpaceOnUse"><circle cx="2" cy="2" r="1" fill="#c7dacd"/></pattern>
    <g id="trees"><circle r="19" fill="#b4d9b7"/><circle cx="19" cy="14" r="14" fill="#90c49e"/><circle cx="-12" cy="18" r="10" fill="#cee5bc"/></g></defs>
    <rect width="800" height="550" fill="url(#grid)"/>
    <path d="M-30 55Q140 -30 405 24T830 20M-20 530Q170 490 420 527T830 480" stroke="#c1e2ef" stroke-width="25" fill="none"/>
    <path d="M57 82H744V474H57Z" stroke="#d3e4d2" stroke-width="34" fill="none" stroke-linejoin="round"/>
    <g fill="#c9d9cb"><rect x="335" y="145" width="92" height="45" rx="7"/><rect x="335" y="180" width="36" height="36" rx="5"/><rect x="538" y="344" width="72" height="50" rx="9"/></g>
    <g transform="translate(750 355)" fill="#416958" text-anchor="middle"><text y="-17">N</text><path d="M0 -12L-8 12L0 7L8 12Z"/></g>)SVG";
    for(auto [x,y]:vector<pair<int,int>>{{203,166},{399,400},{600,202},{165,396},{65,213},{596,466},{260,340},{470,202},{100,52}})
        o<<"<use href='#trees' x='"<<x<<"' y='"<<y<<"'/>";
    auto line=[&](int u,int v,string color,int width,string extra=""){
        auto x=places[u],y=places[v];
        o<<"<line x1='"<<x.x<<"' y1='"<<x.y<<"' x2='"<<y.x<<"' y2='"<<y.y<<"' stroke='"<<color<<"' stroke-width='"<<width<<"' "<<extra<<"/>";
    };
    for(auto [u,v,w]:edges) line(u,v,"white",16);
    for(size_t i=1;i<walk.size();++i){
        line(walk[i-1],walk[i],"#3659db",10);
        line(walk[i-1],walk[i],"white",2,"class='dash' stroke-dasharray='8 14'");
    }
    for(auto [u,v,w]:edges){
        int x=(places[u].x+places[v].x)/2,y=(places[u].y+places[v].y)/2;
        if(u==1 && v==7) x=397;
        o<<"<text x='"<<x<<"' y='"<<y+5<<"' text-anchor='middle' fill='#344662' font-size='14' stroke='white' stroke-width='5' paint-order='stroke'>"<<w<<"</text>";
    }
    for(int i=0;i<N;++i){
        auto p=places[i];
        string fill=i==b?"#3659db":i==a?"#007b60":"white";
        o<<"<g role='button' tabindex='0' aria-label='Go to "<<p.name<<"' onclick='pickPlace("<<i<<")' onkeydown='if(event.key===\"Enter\")pickPlace("<<i<<")' transform='translate("<<p.x<<" "<<p.y<<")'>"
          <<"<rect x='-74' y='-17' width='148' height='40' rx='12' fill='#1b314626'/><rect x='-74' y='-20' width='148' height='40' rx='12' fill='"<<fill<<"'/>"
          <<"<text text-anchor='middle' font-size='15' font-weight='600' fill='"<<(i==a||i==b?"white":"#192942")<<"' y='5'>"<<p.name<<"</text></g>";
    }
    o<<"</svg></div><div class=steps>";
    for(size_t i=0;i<walk.size();++i){
        if(i) o<<" <span>→ "<<r.dist[walk[i]]-r.dist[walk[i-1]]<<" m →</span> ";
        o<<names[walk[i]];
    }
    if(a==b) o<<" · Already at your destination";
    o<<"</div></section></main></form>";
    o<<"<dialog id=lab><div class=between><h1>Algorithm lab</h1><button onclick='this.closest(\"dialog\").close()'>Close</button></div>";
    o<<"<h2>"<<(mode?"BFS · FIFO queue":"Dijkstra · Minimum distance")<<"</h2><p>Explore the full graph from "<<names[a]<<". Move the slider to inspect each expansion.</p>";
    o<<"<input type=range aria-label='Traversal step' min=1 max="<<r.trace.size()<<" value=1 oninput='showStep(this.value)'>";
    int step=0;
    for(const auto& [u,queue]:r.trace){
        o<<"<div class=trace "<<(step?"hidden":"")<<"><b>Step "<<(step+1)<<" · "<<names[u]<<"</b><br>";
        ++step;
        if(mode){
            o<<"Queue after expansion (front first) &nbsp; ";
            if(queue.empty()) o<<"Empty";
            for(int v:queue) o<<" ["<<names[v]<<"] ";
        } else o<<"Final shortest distance from "<<names[a]<<" is "<<r.dist[u]<<" m.";
        o<<"</div>";
    }
    o<<"<h2>Route reconstruction</h2><p>Push the predecessor chain onto the stack</p>";
    for(auto it=walk.rbegin();it!=walk.rend();++it) o<<" ["<<names[*it]<<"] ";
    o<<"<p>Pop into the linked list in walking order</p>";
    for(int i:walk) o<<names[i]<<" → ";
    o<<"null<h2>Binary search tree</h2><p>Read left subtree, node, then right subtree to get the alphabetical directory.</p><svg viewBox='0 0 800 224'>";
    auto draw=[&](auto self,const Tree* t,int lo,int hi,int y,int parent)->void{
        if(!t) return;
        int x=(lo+hi)/2;
        if(y>30) o<<"<line x1='"<<parent<<"' y1='"<<y-56<<"' x2='"<<x<<"' y2='"<<y<<"' stroke='#95a9ce' stroke-width='2'/>";
        self(self,t->left.get(),lo,x,y+56,x);
        self(self,t->right.get(),x,hi,y+56,x);
        o<<"<rect x='"<<x-49<<"' y='"<<y-16<<"' width='98' height='32' rx='8' fill='"<<(t->id==b?"#007b60":"#3452b9")<<"'/><text x='"<<x<<"' y='"<<y+4<<"' text-anchor='middle' fill='white' font-size='12'>"<<names[t->id]<<"</text>";
    };
    draw(draw,campus.tree.get(),0,800,27,0);
    o<<"</svg><h2>Current directory</h2>"<<(args["q"].empty()?"BST traversal · O(V)":binary?"Binary prefix · O(log V + k)":"Linear scan · O(V)")<<" + "<<(nearby?"insertion sort · O(n²) worst case":"merge sort · O(n log n)")<<"<p>V counts facilities, k counts prefix matches and n counts filtered results. Routing costs are separate.</p>";
    o<<R"UI(</dialog><script>
const form=document.getElementById('planner'), fields=form.elements;
function choose(mode){fields.route.value=mode;form.submit()}
function swapEnds(){const id=fields.from.value;fields.from.value=fields.to.value;fields.to.value=id;form.submit()}
function pickPlace(id){fields.to.value=id;form.submit()}
function showStep(n){document.querySelectorAll('.trace').forEach((el,i)=>el.hidden=i+1!=n)}
function themeText(){document.getElementById('theme').textContent=document.body.classList.contains('dark')?'Light mode':'Dark mode'}
function toggleTheme(){const on=document.body.classList.toggle('dark');themeText();try{localStorage.setItem('night',on?'1':'0')}catch{}}
themeText()
</script></body></html>)UI";
    return o.str();
}
#ifndef TESTING
int main(int argc,char** argv){
    if(argc>1 && string(argv[1])=="--text"){terminal();return 0;}
    int server=socket(AF_INET,SOCK_STREAM,0),yes=1;
    setsockopt(server,SOL_SOCKET,SO_REUSEADDR,&yes,sizeof yes);
    sockaddr_in address{};
    address.sin_family=AF_INET;
    address.sin_port=htons(8091);
    address.sin_addr.s_addr=htonl(INADDR_LOOPBACK);
    if(bind(server,(sockaddr*)&address,sizeof address)<0 || listen(server,8)<0){
        perror("Cannot start CampusPath");return 1;
    }
    cout<<"Open http://127.0.0.1:8091 in your browser. Ctrl+C stops the server."<<endl;
    while(true){
        int client=accept(server,nullptr,nullptr);
        if(client<0) continue;
        timeval timeout{2,0};
        setsockopt(client,SOL_SOCKET,SO_RCVTIMEO,&timeout,sizeof timeout);
        string req;
        char buf[4096];
        while(req.size()<16384 && req.find("\r\n\r\n")==string::npos){
            auto count=recv(client,buf,sizeof buf,0);
            if(count<=0) break;
            req.append(buf,count);
        }
        if(req.find("GET /")==0){
            istringstream in(req);
            string method,url;
            in>>method>>url;
            string body=page(url.find("/?")==0?url.substr(2):"");
            string res="HTTP/1.1 200 OK\r\nContent-Type: text/html; charset=utf-8\r\nConnection: close\r\nContent-Length: "+to_string(body.size())+"\r\n\r\n"+body;
            size_t sent=0;
            while(sent<res.size()){
                auto n=send(client,res.data()+sent,res.size()-sent,MSG_NOSIGNAL);
                if(n<=0) break;
                sent+=n;
            }
        }
        close(client);
    }
}
#endif
