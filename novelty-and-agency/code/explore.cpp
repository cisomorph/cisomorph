// A map of ideas: each attempt makes a small random change to one known idea. Walls block some changes.
// Players differ only in which known idea they build on (best of 8 looked at):
//  need = closest to the goal | random | newest = most recent | different = least like what is already known | both = need/different alternating
// Maps: clear | trap (pocket facing the goal) | trap_vast (same trap, 121x the area) | trap_irrelevant (4 extra ways to differ that do not matter)
// args: map player seed [attempts, runs].  Prints share of runs reaching the goal, median attempts (budget if not reached), hidden treasures found of 20 and its standard error
#include <bits/stdc++.h>
using namespace std; mt19937_64 rg; double U(){return (rg()>>11)*0x1p-53;} double Nm(){static normal_distribution<> d;return d(rg);}
typedef array<double,6> P; double d2(const P&a,double x,double y){return hypot(a[0]-x,a[1]-y);}
bool cross(double ax,double ay,double bx,double by,double cx,double cy,double dx,double dy){auto o=[](double px,double py,double qx,double qy,double rx,double ry){return (qx-px)*(ry-py)-(qy-py)*(rx-px)>0;};
  return o(ax,ay,cx,cy,dx,dy)!=o(bx,by,cx,cy,dx,dy)&&o(ax,ay,bx,by,cx,cy)!=o(ax,ay,bx,by,dx,dy);}
int main(int c,char**v){ string map=v[1],pl=v[2]; rg.seed(atoi(v[3])*7919+17); const int N=c>4?atoi(v[4]):3000,R=c>5?atoi(v[5]):200; const double gx=.9,gy=.5;
  bool trap=map!="clear"; int dim=map=="trap_irrelevant"?6:2; double lo=map=="trap_vast"?-5:0,hi=map=="trap_vast"?6:1,tr=map=="trap_vast"?.55:.05;
  int won=0; vector<int> at; double ts=0,t2=0;
  for(int r=0;r<R;r++){ vector<P> k; P s; s.fill(.5); s[0]=trap?.4:.1; k.push_back(s); int hit=N;
    vector<array<double,2>> t(20); for(auto&x:t)x={lo+(hi-lo)*U(),lo+(hi-lo)*U()}; vector<char> got(20,0);
    for(int n=0;n<N;n++){ int b=-1; double bs=-1e18; string m=pl=="both"?(n%2?"need":"different"):pl;
      if(m=="random")b=rg()%k.size(); else if(m=="newest")b=k.size()-1-rg()%min<size_t>(8,k.size());
      else for(int j=0;j<8;j++){int i=rg()%k.size(); double sc; if(m=="need")sc=-d2(k[i],gx,gy);
        else{ priority_queue<double> q; for(size_t z=0;z<k.size();z++)if((int)z!=i){double e=0;for(int a=0;a<dim;a++)e+=(k[z][a]-k[i][a])*(k[z][a]-k[i][a]); if(q.size()<10)q.push(e);else if(e<q.top()){q.pop();q.push(e);}} sc=0;int z=max<int>(q.size(),1);while(!q.empty()){sc+=sqrt(q.top());q.pop();}sc/=z;}
        if(sc>bs){bs=sc;b=i;}}
      P o=k[b],p=o; bool ok=true; for(int a=0;a<dim;a++){p[a]+=.04*Nm(); if(p[a]<(a<2?lo:0)||p[a]>(a<2?hi:1))ok=false;}
      if(ok&&trap&&(cross(o[0],o[1],p[0],p[1],.6,.15,.6,.85)||cross(o[0],o[1],p[0],p[1],.3,.15,.6,.15)||cross(o[0],o[1],p[0],p[1],.3,.85,.6,.85)))ok=false;
      if(!ok)continue;
      k.push_back(p); if(hit==N&&d2(p,gx,gy)<.05)hit=n+1; for(int i=0;i<20;i++)if(!got[i]&&d2(p,t[i][0],t[i][1])<tr)got[i]=1; }
    won+=hit<N; at.push_back(hit); double f=accumulate(got.begin(),got.end(),0); ts+=f;t2+=f*f; }
  sort(at.begin(),at.end()); double m=ts/R; printf("%s,%s,%.3f,%d,%.2f,%.2f\n",v[1],v[2],won/double(R),at[R/2],m,sqrt((t2/R-m*m)/R)); }
