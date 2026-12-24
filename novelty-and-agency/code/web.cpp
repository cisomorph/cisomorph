// args: policy(random|fashion|web|scrambled|evolve) fidelity upkeep(1: foundations must survive, 0: not) seed memory library generations people
#include <bits/stdc++.h>
using namespace std; int N=200,C=8,BASE=6,GEN=400; double L=0; mt19937_64 rg;
double U(){return uniform_real_distribution<>(0,1)(rg);} int I(int n){return rg()%n;} double Nm(){return normal_distribution<>(0,1)(rg);}
struct T{bool lib;double v;vector<int>anc;}; vector<T>te; map<pair<int,int>,int>rec; // anc = every non-basic thing needed, incl. itself; its size is the assembly index
int make(int a,int b){if(a>b)swap(a,b);auto it=rec.find({a,b});if(it!=rec.end())return it->second;
  if(U()>.2)return rec[{a,b}]=-1; T t;t.v=U();t.lib=L>0&&U()<L;set_union(te[a].anc.begin(),te[a].anc.end(),te[b].anc.begin(),te[b].anc.end(),back_inserter(t.anc));
  int id=te.size();t.anc.push_back(id);te.push_back(t);return rec[{a,b}]=id;}
struct P{vector<int>h;double w,f;};
int main(int c,char**a){string pol=a[1];double fid=atof(a[2]);bool up=atoi(a[3]);rg.seed(atoi(a[4])*7919+13);
  C=atoi(a[5]);L=atof(a[6]);GEN=atoi(a[7]);N=atoi(a[8]);te.resize(BASE);for(auto&t:te)t.v=0; vector<P>p(N);for(auto&x:p)x.w=(pol=="web"||pol=="scrambled")?1:0;
  double dep=0,mx=0,kinds=0,pay=0,lost=0,wm=0;int m=0; vector<char>was;
  for(int g=1;g<=GEN;g++){
    for(auto&x:p){auto pk=[&]{int i=I(BASE+x.h.size());return i<BASE?i:x.h[i-BASE];};int o=make(pk(),pk());if(o>=0&&find(x.h.begin(),x.h.end(),o)==x.h.end())x.h.push_back(o);}
    vector<int>n(te.size(),0);for(auto&x:p)for(int o:x.h)n[o]++;
    vector<char>ok(te.size(),0);vector<double>y(te.size(),0),imp(te.size(),0);vector<int>al;
    for(size_t o=BASE;o<te.size();o++)if(n[o]){al.push_back(o);ok[o]=1;if(up)for(int q:te[o].anc)if(!n[q]&&!te[q].lib){ok[o]=0;break;} if(ok[o])y[o]=te[o].v/(1+n[o]/20.);}
    for(int o:al)if(ok[o])for(int q:te[o].anc)if(q!=o&&n[q])imp[q]+=y[o]*n[o]; for(int o:al)imp[o]/=n[o]; // what would be lost, per person keeping it alive
    if(pol=="scrambled"){vector<double>z;for(int o:al)z.push_back(imp[o]);shuffle(z.begin(),z.end(),rg);for(size_t i=0;i<al.size();i++)imp[al[i]]=z[i];}
    double d=0,k=0,M=0;for(int o:al)if(ok[o]){d+=double(te[o].anc.size())*n[o];k+=n[o];M=max(M,double(te[o].anc.size()));}
    double tot=0;for(auto&x:p){x.f=0;for(int o:x.h)x.f+=y[o];tot+=x.f/N;}
    was.resize(te.size(),0);double ls=0;for(size_t o=0;o<te.size();o++){if(was[o]&&!ok[o])ls++;was[o]=ok[o];}
    if(g>GEN-100){dep+=k?d/k:0;mx+=M;kinds+=al.size();pay+=tot;lost+=ls;for(auto&x:p)wm+=x.w/N;m++;}
    vector<int>r(N);iota(r.begin(),r.end(),0);shuffle(r.begin(),r.end(),rg);stable_sort(r.begin(),r.end(),[&](int i,int j){return p[i].f>p[j].f;});
    vector<P>q(N);for(auto&x:q){P&t=p[r[I(N/4)]];x.w=t.w;if(pol=="evolve")x.w=max(0.,x.w+.05*Nm());
      for(int o:t.h)if(U()<fid)x.h.push_back(o); P&s=p[I(N)];if(!s.h.empty()){int o=s.h[I(s.h.size())];if(U()<fid&&find(x.h.begin(),x.h.end(),o)==x.h.end())x.h.push_back(o);}
      while((int)x.h.size()>C){int b=0;if(pol=="random")b=I(x.h.size());else{double lo=1e18;for(size_t i=0;i<x.h.size();i++){double s=y[x.h[i]]+x.w*imp[x.h[i]]+1e-9*U();if(s<lo){lo=s;b=i;}}}x.h.erase(x.h.begin()+b);}}
    p=q;}
  printf("%s,%s,%s,%s,%s,%s,%s,%s,%.3f,%.1f,%.1f,%.3f,%.2f,%.3f\n",a[1],a[2],a[3],a[4],a[5],a[6],a[7],a[8],dep/m,mx/m,kinds/m,pay/m,lost/m,wm/m);}
