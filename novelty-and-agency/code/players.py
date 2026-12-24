"""Walkers take +1/-1 steps for T steps. Worlds: HOME (end near 0), FAR (end far from 0),
and NEW (end exactly 100 away), which no player has a ready-made response for.
Rules: 0=steer to zero, 1=coin flip, 2=follow the past (memory .9)."""
import numpy as np, sys
rng=np.random.default_rng(int(sys.argv[1]) if len(sys.argv)>1 else 1)
R,T,K,A,G=20000,1000,50,.9,.05
miss={'HOME':lambda d:d,'FAR':lambda d:-d,'NEW':lambda d:abs(d-100)}
def bias(rule,S,n):
    return np.choose(rule,[-np.clip(G*S,-1,1),np.zeros(R),A*S/max(n,1)])
def imagine(S,n,world,M=5):
    """planner's inner model: M imagined endings per rule -> expected miss"""
    h=T-n; n=max(n,1); k=np.arange(n+1,T+1)
    mean=[np.sign(S)*np.maximum(abs(S)-h,0),S,S*(T/n)**A]
    sd=[(1/(2*G))**.5,h**.5,np.sum((T/k)**(2*A))**.5]
    return np.array([miss[world](abs(m+s*rng.standard_normal((M,R)))).mean(0) for m,s in zip(mean,sd)])
def choose(p,S,n,w):
    if p=='ant': return np.full(R,2)
    if p=='thermostat': return np.zeros(R,int)
    if p=='switcher (NEW->steer)': return np.full(R,{'HOME':0,'FAR':2,'NEW':0}[w])
    if p=='switcher (NEW->follow)': return np.full(R,{'HOME':0,'FAR':2,'NEW':2}[w])
    if p=='dice': return rng.integers(0,3,R)
    q=imagine(S,n,w)
    if p=='planner, scrambled': q=rng.permuted(q,axis=0)
    return q.argmin(0)
def mi(z,a):
    j=np.histogram2d(z,a,bins=[[-.5,.5,1.5,2.5],[-.5,.5,1.5]])[0]/len(z)
    e=j.sum(1,keepdims=True)*j.sum(0,keepdims=True); k=j>0
    return (j[k]*np.log2(j[k]/e[k])).sum()
def F(z,a,d):
    """I(action; internal choice | exact position) in bits, minus shuffled null (world, time fixed)"""
    tot=n=0
    for v in np.unique(d):
        i=np.nonzero(d==v)[0]
        if v==0 or len(i)<50: continue
        null=np.mean([mi(rng.permutation(z[i]),a[i]) for _ in range(5)])
        tot+=len(i)*(mi(z[i],a[i])-null); n+=len(i)
    return tot/n
marks=[100,180,320,560,1000]
print(f"{'player':24}{'world':6}{'theta':>7}{'F bits':>8}{'|S|end':>8}{'miss':>8}")
for p in ['ant','thermostat','switcher (NEW->steer)','switcher (NEW->follow)','dice','planner','planner, scrambled']:
    for w in miss:
        S=np.zeros(R); g=[]
        for n in range(T):
            if n%K==0: rule=choose(p,S,n,w)
            x=np.where(rng.random(R)<.5*(1+bias(rule,S,n)),1,-1)
            if n==500: f=F(rule,(x*np.sign(S)>0).astype(int),abs(S))
            S+=x
            if n+1 in marks: g.append(np.sqrt(np.mean(S**2)))
        th=np.polyfit(np.log(marks),np.log(g),1)[0]
        m=abs(abs(S)-100).mean() if w=='NEW' else np.nan
        print(f"{p:24}{w:6}{th:7.2f}{f:8.3f}{abs(S).mean():8.1f}{m:8.1f}")
