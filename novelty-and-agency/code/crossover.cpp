// Exact (no sampling) mean and spread of D in the triggering urn, from the full probability distribution.
// args: nu steps (N0=1, rho=4).  Prints nu, n, mean, std, theta over the preceding decade.
#include <bits/stdc++.h>
using namespace std; int main(int c,char**v){ double nu=atof(v[1]),rho=4; int T=atoi(v[2]);
  vector<double> p(T+2,0); p[0]=1; int lo=0,hi=0; map<int,array<double,2>> o; set<int> mk; for(int n=T;n>=100;n/=10)mk.insert(n);
  for(int n=0;n<T;n++){ double carry=0,b=1+rho*n;
    #pragma GCC ivdep
    for(int d=hi+1;d>lo;d--){double q=(1+nu*(d-1))/(b+(nu+1)*(d-1)),r=(1+nu*d)/(b+(nu+1)*d); p[d]=p[d]*(1-r)+p[d-1]*q;}
    p[lo]*=1-(1+nu*lo)/(b+(nu+1)*lo); hi++; while(p[lo]<1e-20)p[lo++]=0; while(p[hi]<1e-20)p[hi--]=0;
    if(mk.count(n+1)){double s=0,m=0,q=0;for(int d=lo;d<=hi;d++){s+=p[d];m+=p[d]*d;}m/=s;for(int d=lo;d<=hi;d++)q+=p[d]*(d-m)*(d-m);o[n+1]={m,sqrt(q/s)};}}
  double pm=0,ps=0; for(auto&x:o){ if(pm)printf("%g,%d,%.2f,%.3f,%.4f\n",nu,x.first,x.second[0],x.second[1],log(x.second[1]/ps)/log(x.second[0]/pm)); pm=x.second[0];ps=x.second[1];}}
