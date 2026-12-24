// args: condition seed [size limit, default 24]
// Players join strings; needs (strings) pay by fit. Prints one CSV row per time window.
#include <bits/stdc++.h>
using namespace std; typedef string S;
const int P=200,BU=5,Q=10,GEN=600,INV=8; int CAP=24; mt19937_64 rg;
double U(){return uniform_real_distribution<>(0,1)(rg);} double Nm(){return normal_distribution<>(0,1)(rg);} int I(int n){return rg()%n;}
// exact assembly index: fewest joins, reusing anything already made (iterative deepening)
bool dfs(const S&t,vector<S>&h,int left){ size_t mx=0; for(auto&x:h)mx=max(mx,x.size());
  if((mx<<left)<t.size())return false; vector<S> c;
  for(auto&x:h)for(auto&y:h){S z=x+y; if(z.size()>t.size())continue; if(z==t)return true;
    if(left>1&&t.find(z)!=S::npos&&find(h.begin(),h.end(),z)==h.end())c.push_back(z);}
  if(left<=1)return false; sort(c.begin(),c.end(),[](const S&a,const S&b){return a.size()!=b.size()?a.size()>b.size():a<b;}); c.erase(unique(c.begin(),c.end()),c.end());
  // joins may be reordered so lengths never decrease
  for(auto&z:c){ if(h.size()>2&&z.size()<h.back().size())continue; h.push_back(z); bool r=dfs(t,h,left-1); h.pop_back(); if(r)return true;} return false;}
int slow(const S&t){ if(t.size()==1)return 0; for(int d=1;;d++){vector<S>h={"a","b"}; if(dfs(t,h,d))return d;}}
// fast exact: (length-1) minus the most joins saved by reusing repeated, non-overlapping pieces
unordered_map<S,int> sv;
int save(vector<S> f){ f.erase(remove_if(f.begin(),f.end(),[](const S&x){return x.size()<2;}),f.end()); sort(f.begin(),f.end());
  S key; for(auto&x:f)key+=x+"|"; auto it=sv.find(key); if(it!=sv.end())return it->second; int best=0;
  for(size_t i=0;i<f.size();i++)for(size_t p=0;p<f[i].size();p++)for(size_t k=2;p+k<=f[i].size();k++){S s=f[i].substr(p,k);
    for(size_t j=i;j<f.size();j++)for(size_t q=(j==i?p+k:0);q+k<=f[j].size();q++) if(f[j].compare(q,k,s)==0){
      vector<S>g; for(size_t m=0;m<f.size();m++)if(m!=i&&m!=j)g.push_back(f[m]); g.push_back(s); g.push_back(f[i].substr(0,p));
      if(i==j){g.push_back(f[i].substr(p+k,q-p-k));} else {g.push_back(f[i].substr(p+k)); g.push_back(f[j].substr(0,q));} g.push_back(f[j].substr(q+k));
      best=max(best,int(k)-1+save(g));}}
  return sv[key]=best;}
unordered_map<S,int> memo; int ai(const S&t){auto it=memo.find(t); if(it!=memo.end())return it->second; if(sv.size()>3000000)sv.clear(); return memo[t]=int(t.size())-1-save({t});}
double fit1(const S&o,const S&d){int b=0; for(size_t i=0;i<o.size();i++)for(size_t j=0;j<d.size();j++){int k=0;while(i+k<o.size()&&j+k<d.size()&&o[i+k]==d[j+k])k++; b=max(b,k);} return double(b)/max(o.size(),d.size());}
struct Ag{double x,ls;int M;vector<pair<S,double>>inv;double f;};
S rs(int l){S s;while(l--)s+="ab"[I(2)];return s;}
int main(int c,char**v){ S cond=v[1]; int seed=atoi(v[2]); rg.seed(seed*7919+1); if(c>3)CAP=atoi(v[3]);
  if(cond=="test"){for(S s:{"aa","aaaa","aaaaaaa","abab","abababab","aabbab","abbabaabbaababba"})cout<<s<<" "<<ai(s)<<"\n"; int bad=0,n=0; for(int l=1;l<=10;l++)for(int m=0;m<(1<<l);m++){S z;for(int i=0;i<l;i++)z+="ab"[m>>i&1]; n++; bad+=ai(z)!=slow(z);} cout<<"checked "<<n<<" mismatches "<<bad<<"\n"; return 0;}
  bool imag=cond!="no_imagination",scr=cond=="scrambled",sel=cond!="no_selection"; S src=cond=="outside"?"o":cond=="frozen"?"f":"s";
  vector<Ag>A(P); for(auto&a:A){a.x=U();a.ls=0;a.M=0;} vector<S>need(Q);vector<int>age(Q,0); for(auto&d:need)d=rs(2+I(3));
  int solved=0; set<S> adopted; double im=0,mean_a=0,As=0,fitm=0,dep=0,ns=0; int w=0;
  for(int t=1;t<=GEN;t++){ unordered_map<S,double>fc; map<S,int>cnt; set<S>hit;
    auto fit=[&](const S&o){auto it=fc.find(o);if(it!=fc.end())return it->second;double b=0;for(auto&d:need)b=max(b,fit1(o,d));return fc[o]=b;};
    for(auto&a:A){a.f=0;for(auto&p:a.inv)p.second*=.9;
      for(int k=0;k<BU;k++){S o; if(a.inv.empty()||U()<a.x){ double bp=-1e9; for(int m=0;m<=a.M;m++){S z; do{ auto pk=[&]{int i=I(a.inv.size()+2);return i<2?S(1,"ab"[i]):a.inv[i-2].first;}; z=pk();z+=pk();}while(z.size()>CAP);
            double p=(scr?0:fit(z))+exp(a.ls)*Nm(); if(p>bp){bp=p;o=z;}} a.f-=.005*a.M; }
        else o=max_element(a.inv.begin(),a.inv.end(),[](auto&p,auto&q){return p.second<q.second;})->first;
        double y=fit(o); a.f+=y; fitm+=y/(P*BU); cnt[o]++; if(find(need.begin(),need.end(),o)!=need.end())hit.insert(o);
        auto it=find_if(a.inv.begin(),a.inv.end(),[&](auto&p){return p.first==o;}); if(it!=a.inv.end())it->second=y; else{a.inv.push_back({o,y}); if(a.inv.size()>INV)a.inv.erase(min_element(a.inv.begin(),a.inv.end(),[](auto&p,auto&q){return p.second<q.second;}));}}}
    double NT=P*BU,s=0,ma=0; vector<S>all; double N2=0; for(auto&p:cnt){ if(p.second>1){int k=ai(p.first); s+=exp(k)*(p.second-1)/NT; ma+=k*p.second; N2+=p.second;} for(int i=0;i<p.second;i++)all.push_back(p.first); if(p.second>=20)adopted.insert(p.first);} ma/=max(N2,1.);
    for(auto&a:A){im+=(a.M>0)/double(P);dep+=a.M*a.x/double(P);} As+=s;mean_a+=ma;w++; for(auto&d:need)ns+=d.size()/double(Q);
    for(int i=0;i<Q;i++){age[i]++; bool h=hit.count(need[i]); if(src=="f"){if(h&&age[i]<100000){solved++;age[i]=100000;}continue;}
      if(h)solved++; if(h||age[i]>30){age[i]=0; if(src=="o")need[i]=rs(2+I(15)); else{auto pc=[&]{S q=all[I(all.size())];int i=I(q.size());return q.substr(i,1+I(q.size()-i));}; S z=pc()+pc(); if(z.size()>CAP)z.resize(CAP); int j=I(z.size());z[j]=z[j]=='a'?'b':'a';need[i]=z;}}}
    if(t%100==0){printf("%s,%d,%d,%.3f,%.3f,%.3f,%.3f,%d,%zu,%.3f,%.2f\n",cond.c_str(),seed,t,im/w,dep/w,mean_a/w,As/w,solved,adopted.size(),fitm/w,ns/w);im=dep=mean_a=As=fitm=ns=0;w=0;}
    vector<int>o(P);iota(o.begin(),o.end(),0);shuffle(o.begin(),o.end(),rg); if(sel)stable_sort(o.begin(),o.end(),[&](int i,int j){return A[i].f>A[j].f;});
    vector<Ag>B(P);for(auto&b:B){b=A[o[I(sel?P/4:P)]];b.x=min(1.,max(.02,b.x+.05*Nm()));b.ls=max(-4.,b.ls+.1*Nm());if(imag){double u=U();b.M=min(8,max(0,b.M+(u<.05?-1:u<.1?1:0)));}} A=B;}
}
