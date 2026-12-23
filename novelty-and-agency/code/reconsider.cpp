// 20 kinds of difference. Two pay off (.3 per try), the rest hardly (.02). Everyone learns by trying, and completely rules out
// a kind once 20 tries show it below half the best. At a random time (4000-6000 of 10000) the world may change:
//  none | loud: the two good kinds stop, two others start (.3) | quiet: the good ones go on, two others become much better (.8)
// Hearsay: with chance e per try, a free result from a random kind; a share "lies" of it is a false find.
// Players: closed | restless:S (forgets everything every S tries) | waits (reconsiders on a contradiction) | seeks:s (same, and spends share s on ruled-out kinds)
//  contradiction = own finds over 100 tries fall below half of what was believed (retest all), or 2 finds in the last 10 results from a ruled-out kind (retest it)
// args: change e lies player seed.  Prints finds per 100 tries: before the change (3000-4000), after (8000-10000), its standard error, and whole run
#include <bits/stdc++.h>
using namespace std; mt19937_64 rg; double U(){return (rg()>>11)*0x1p-53;} int I(int n){return rg()%n;}
int main(int c,char**v){ string ch=v[1],pl=v[4]; double e=atof(v[2]),lies=atof(v[3]),q=0; rg.seed(atoi(v[5])*7919+23); if(pl.find(':')!=string::npos){q=stod(pl.substr(pl.find(':')+1));pl=pl.substr(0,pl.find(':'));}
  const int K=20,T=10000,R=1000; bool lis=pl=="waits"||pl=="seeks"; double A=0,B=0,B2=0,W=0;
  for(int r=0;r<R;r++){ vector<double> p(K,.02); vector<int> o(K); iota(o.begin(),o.end(),0); shuffle(o.begin(),o.end(),rg); p[o[0]]=p[o[1]]=.3; int tc=4000+I(2001);
    vector<double> n(K,0),f(K,0); vector<char> out(K,0); vector<deque<int>> hs(K); double ex=0,ac=0; int w=0; double b=0,a=0,all=0;
    auto reopen=[&](int k){n[k]=f[k]=0;out[k]=0;hs[k].clear();};
    auto hear=[&](int k,int y){ if(!lis||!out[k])return; hs[k].push_back(y); if(hs[k].size()>10)hs[k].pop_front(); if(accumulate(hs[k].begin(),hs[k].end(),0)>=2)reopen(k); };
    for(int t=0;t<T;t++){ if(t==tc&&ch!="none"){ if(ch=="loud")p[o[0]]=p[o[1]]=.02; p[o[2]]=p[o[3]]=ch=="loud"?.3:.8; }
      if(pl=="restless"&&t&&t%int(q)==0)for(int k=0;k<K;k++)reopen(k);
      vector<int> in,no; for(int k=0;k<K;k++)(out[k]?no:in).push_back(k);
      bool look=pl=="seeks"&&!no.empty()&&U()<q; int k=look?no[I(no.size())]:in[I(in.size())]; int y=U()<p[k]; all+=y; if(t>=3000&&t<4000)b+=y; if(t>=8000)a+=y;
      if(look)hear(k,y); else { if(n[k]>=20){ex+=f[k]/n[k];ac+=y;w++;} n[k]++;f[k]+=y;
        double best=0;for(int j:in)if(n[j]>=20)best=max(best,f[j]/n[j]); for(int j:in)if(n[j]>=20&&f[j]/n[j]<best/2){out[j]=1;hs[j].clear();} }
      if(w>=100){ if(lis&&ex>=5&&ac<ex/2)for(int j=0;j<K;j++)reopen(j); ex=ac=w=0; }
      if(e>0&&U()<e){int j=I(K);hear(j,U()<lies||U()<p[j]);} }
    A+=b/10/R;B+=a/20/R;B2+=a/20*a/20/R;W+=all/100/R; }
  printf("%s,%s,%s,%s,%.1f,%.1f,%.2f,%.1f\n",v[1],v[2],v[3],v[4],A,B,sqrt((B2-B*B)/R),W); }
