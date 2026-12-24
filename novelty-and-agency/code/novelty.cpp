// Does the arrival of new things fluctuate like chance?  std(D) ~ mean(D)^theta, D = number of distinct new things.
// args: world seed [steps, runs per batch, nu]; the last three are only for the "triggered" world.   Prints world, theta over the last decade, standard error (10 batches), mean D, std D.
#include <bits/stdc++.h>
using namespace std; mt19937_64 rg; double U(){return (rg()>>11)*0x1p-53;}
int main(int c,char**v){ string w=v[1]; rg.seed(atoi(v[2])*7919+5);
  const int B=10; int R=w=="recipes"||w=="recipes_no_building"?200:1000, T=w[0]=='r'?20000:100000; // R runs per batch
  if(c>4){T=atoi(v[3]);R=atoi(v[4]);}
  vector<int> mk; for(int i=0;i<=10;i++)mk.push_back(lround(T*pow(10.,-1+i/10.)));
  // urn with triggering (Tria et al.): each new thing adds nu+1 unseen possibilities, each draw adds rho copies
  double N0=1,nu=0,rho=4; bool urn=true;
  if(w=="triggered"&&c>5)nu=atof(v[5]); else if(w=="triggered_slow"||w=="matched_pace")nu=2; else if(w=="triggered_fast")nu=6; else if(w=="triggered_very_fast")nu=12;
  else if(w=="expands_untriggered"){N0=100;rho=1;} else urn=false;
  auto P=[&](double D,int n){return (N0+nu*D)/(N0+(nu+1)*D+rho*n);};
  vector<double> pace; if(w=="matched_pace"){pace.assign(T,0);for(int r=0;r<4000;r++){double D=0;for(int n=0;n<T;n++){double p=P(D,n);pace[n]+=p/4000;D+=U()<p;}}urn=false;}
  vector<double> th; double lm=0,ls=0;
  for(int b=0;b<B;b++){ vector<double>s1(mk.size(),0),s2(mk.size(),0);
    for(int r=0;r<R;r++){ double D=0; size_t k=0; double own=.05+.1*U(); int base=w=="recipes"?20:2000; unordered_set<uint64_t> tried;
      for(int n=0;n<T;n++){
        if(urn)D+=U()<P(D,n);
        else if(w=="constant_rate")D+=U()<.1;
        else if(w=="matched_pace")D+=U()<pace[n];
        else if(w=="hidden_rates")D+=U()<own;
        else { uint64_t m=base+(w=="recipes"?(uint64_t)D:0),i=rg()%m,j=rg()%m; if(i>j)swap(i,j); if(tried.insert(i<<32|j).second&&U()<.2)D++; }
        if(k<mk.size()&&n+1==mk[k]){s1[k]+=D;s2[k]+=D*D;k++;}}}
    double sx=0,sy=0,xx=0,xy=0,K=mk.size(); for(size_t k=0;k<mk.size();k++){double m=s1[k]/R,s=sqrt((s2[k]/R-m*m)*R/(R-1)),x=log(m),y=log(s);sx+=x;sy+=y;xx+=x*x;xy+=x*y;if(k+1==mk.size()){lm+=m/B;ls+=s/B;}}
    th.push_back((K*xy-sx*sy)/(K*xx-sx*sx)); }
  double m=accumulate(th.begin(),th.end(),0.)/B,q=0;for(double t:th)q+=(t-m)*(t-m); printf("%s,%.3f,%.3f,%.1f,%.1f\n",v[1],m,sqrt(q/(B-1)/B),lm,ls);}
