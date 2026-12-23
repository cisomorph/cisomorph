"""How fast does deviation from expectation grow?  size ~ n^theta
Each step is +1/-1. a = memory strength (chance of following the past average)."""
import numpy as np
rng=np.random.default_rng(1)
RUNS,N=4000,100_000
marks=np.unique(np.logspace(3,5,15).astype(int))
def walk(bias):
    S=np.zeros(RUNS); out=[]; ms=set(marks.tolist())
    for n in range(N):
        S+=np.where(rng.random(RUNS)<.5*(1+bias(S,n)),1,-1)
        if n+1 in ms: out.append(np.sqrt(np.mean(S**2)))
    return np.polyfit(np.log(marks),np.log(out),1)[0],out[-1]
mem=lambda a:(lambda S,n:a*S/max(n,1))
steer=lambda S,n:-np.clip(.05*S,-1,1)
for a in (0,.25,.4,.6,.75,.9):
    t,r=walk(mem(a)); print(f"memory a={a:<4} theta={t:.3f} theory={max(.5,a):.2f} final rms={r:.0f}")
t,r=walk(steer); print(f"steering      theta={t:.3f} final rms={r:.1f}")
# primes: psi(x)-x
M=10**8
s=np.ones(M+1,bool); s[:2]=False
for i in range(2,int(M**.5)+1):
    if s[i]: s[i*i::i]=False
p=np.nonzero(s)[0]; del s
v=[p.astype(float)]; w=[np.log(p)]
for k in range(2,27):
    q=p[p<=M**(1/k)+1]; q=q[q.astype(float)**k<=M]
    v.append(q.astype(float)**k); w.append(np.log(q))
v=np.concatenate(v); w=np.concatenate(w); o=np.argsort(v); v=v[o]; c=np.cumsum(w[o])
xs=[];rs=[]
for lo in np.arange(3,8,.5):
    x=np.floor(np.logspace(lo,lo+.5,4000))
    e=c[np.searchsorted(v,x,side='right')-1]-x
    xs.append(lo+.25); rs.append(np.sqrt(np.mean(e**2/x)))
    print(f"primes x~10^{lo+.25:.2f}  rms error/sqrt(x)={rs[-1]:.3f}")
print("primes theta=%.3f"%(.5+np.polyfit(xs,np.log10(rs),1)[0]))
