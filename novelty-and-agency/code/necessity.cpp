// Needed and unneeded inventions in one world, equally easy per attempt. 100 searchers, success .01 each per tick.
// News of an invention takes 10 ticks to spread, so others may invent the same thing independently ("double").
// args: world seed [ticks].  Per kind: theta (spread ~ mean^theta, last decade), standard error, mean, spread, share of doubles,
// then for needed ones the spread of the gap (needs so far minus inventions so far) at 1/10 of the run and at the end
#include <bits/stdc++.h>
using namespace std; mt19937_64 rg; double U(){return (rg()>>11)*0x1p-53;} int I(int n){return rg()%n;}
int main(int c,char**v){ string w=v[1]; rg.seed(atoi(v[2])*7919+11); const int B=10,R=100,LAG=10,POOL=1000; int T=w=="bred_growing_effort"?10000:100000; if(c>3)T=atoi(v[3]); double g1[2]={0,0},g2[2]={0,0};
  vector<double> cdf; {double p=pow(.99,100),s=p;for(int k=0;k<30;k++){cdf.push_back(s);p*=(100.-k)/(k+1)*.01/.99;s+=p;}}
  vector<int> mk; for(int i=0;i<=10;i++)mk.push_back(lround(T*pow(10.,-1+i/10.)));
  vector<double> th[2]; double lm[2]={0,0},ls[2]={0,0},fnd[2]={0,0},dbl[2]={0,0};
  for(int b=0;b<B;b++){ vector<array<double,2>> s1(11,{0,0}),s2(11,{0,0});
    for(int r=0;r<R;r++){ double D[2]={0,0}; size_t k=0; vector<int> open,pos,ft; vector<char> two; deque<int> q; // needs
      vector<int> uf(POOL,-1); vector<char> ut(POOL,0); int hot=0;                                                 // unneeded pool
      auto add=[&]{pos.push_back(open.size());open.push_back(ft.size());ft.push_back(-1);two.push_back(0);};
      if(w=="constant_push")for(int i=0;i<POOL;i++)add();
      if(w=="bred_growing_effort"){double op=0;for(int n=0;n<T;n++){op+=.05; int o=int(op); int f=binomial_distribution<int>(o,.05)(rg); D[0]+=f; op+=2*binomial_distribution<int>(f,.5)(rg)-f;
          if(n+1==mk[k]){s1[k][0]+=D[0];s2[k][0]+=D[0]*D[0];k++;}} continue;}
      for(int n=0;n<T;n++){
        if((w=="pressure_steady_needs"&&n%2==0)||((w=="pressure_random_needs"||w=="ignored_random_needs")&&U()<.5)||(w=="bred_limited_effort"&&n%20==0))add();
        while(!q.empty()&&ft[q.front()]+LAG<=n){int x=q.front();q.pop_front();int l=open.back();open[pos[x]]=l;pos[l]=pos[x];open.pop_back(); if(w=="constant_push")add();}
        double pn=w=="constant_push"||w=="ignored_random_needs"?.5:min(1.,open.size()/20.); int s=0;double u=U();while(s<30&&u>cdf[s])s++;
        while(s--){ if(!open.empty()&&U()<pn){int x=open[I(open.size())]; if(ft[x]<0){ft[x]=n;q.push_back(x);D[0]++;fnd[0]++; if(w=="bred_limited_effort"&&U()<.5){add();add();}} else if(!two[x]){two[x]=1;dbl[0]++;}}
          else{ int x=w=="fad"&&U()<.95?hot:I(POOL); if(uf[x]>=0&&uf[x]+LAG<=n){uf[x]=-1;ut[x]=0;if(x==hot){hot=x=I(POOL);if(uf[x]+LAG<=n){uf[x]=-1;ut[x]=0;}}}
            if(uf[x]<0){uf[x]=n;D[1]++;fnd[1]++;} else if(!ut[x]){ut[x]=1;dbl[1]++;}}}
        if(n+1==mk[k]){if(k%10==0){double g=ft.size()-D[0];g1[k/10]+=g/(B*R);g2[k/10]+=g*g/(B*R);} for(int j=0;j<2;j++){s1[k][j]+=D[j];s2[k][j]+=D[j]*D[j];}k++;}}}
    for(int j=0;j<2;j++){ if(s1[0][j]==0)continue; double sx=0,sy=0,xx=0,xy=0; for(int k=0;k<11;k++){double m=s1[k][j]/R,s=sqrt((s2[k][j]/R-m*m)*R/(R-1)),x=log(m),y=log(s);sx+=x;sy+=y;xx+=x*x;xy+=x*y;if(k==10){lm[j]+=m/B;ls[j]+=s/B;}}
      th[j].push_back((11*xy-sx*sy)/(11*xx-sx*sx)); }}
  for(int j=0;j<2;j++)if(th[j].size()){double m=0,q=0;for(double t:th[j])m+=t/B;for(double t:th[j])q+=(t-m)*(t-m);
    printf("%s,%s,%.3f,%.3f,%.0f,%.1f,%.3f,%.1f,%.1f\n",v[1],j?"unneeded":"needed",m,sqrt(q/(B-1)/B),lm[j],ls[j],fnd[j]?dbl[j]/fnd[j]:NAN,j?NAN:sqrt(g2[0]-g1[0]*g1[0]),j?NAN:sqrt(g2[1]-g1[1]*g1[1]));}}
