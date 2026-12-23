"""Does imagination evolve? All players sense the same payoff table (8 bins of |end position|) and |S|.
Reflex = evolved linear map senses->rule. Imagination = M imagined endings per rule using an EVOLVED
(initially random) world model, weighted by evolved w. Everyone starts with M=0."""
import numpy as np, sys
from multiprocessing import Pool
P,E,T,K,GEN,B,W=200,8,200,20,400,8,15.
def table(rng,n):
    v=rng.random((n,B)); v-=v.min(1,keepdims=True); return v/v.max(1,keepdims=True)
def pay(tab,d): # tab (E,B); d (...,E)
    return tab[np.arange(tab.shape[0]),np.minimum(d/W,B-1).astype(int)]
def play(g,tab,rng,scramble=False,lesion=False):
    p,e=len(g['M']),len(tab); S=np.zeros((p,e)); M=g['M']*(not lesion); mx=M.max()
    for n in range(T):
        if n%K==0:
            sc=np.einsum('prb,eb->per',g['R'],tab-.5)+g['s'][:,None]*S[...,None].__abs__()/100+g['b'][:,None]
            if mx:
                gr=np.clip(g['g'],-3,3)[None,:,None]*np.log(T/max(n,5))
                z=rng.standard_normal((mx,p,e,3))*np.exp(g['sd'])[None,:,None]*(T-n)**.5
                im=np.abs(S[None,...,None]*np.exp(gr)+z)
                val=np.moveaxis(pay(tab,np.moveaxis(im,2,-1)),-1,2)
                use=(np.arange(mx)[:,None]<M)[:,:,None,None]
                val=(val*use).sum(0)/np.maximum(M,1)[:,None,None]
                if scramble: val=rng.permuted(val,axis=2)
                sc=sc+g['w'][:,None,None]*val
            rule=sc.argmax(2)
        bias=np.where(rule==0,-np.clip(.05*S,-1,1),np.where(rule==2,.9*S/max(n,1),0))
        S+=np.where(rng.random((p,e))<.5*(1+bias),1,-1)
    return pay(tab,abs(S)).mean(1)
def run(a):
    name,world,cost,scr,seed=a; rng=np.random.default_rng([seed,sum(map(ord,name))])
    g=dict(R=rng.normal(0,.3,(P,3,B)),s=rng.normal(0,.3,(P,3)),b=rng.normal(0,.3,(P,3)),
           g=rng.normal(0,.5,(P,3)),sd=rng.normal(0,1,(P,3)),w=rng.normal(0,1,P),M=np.zeros(P,int))
    fixed=table(rng,{'SAME':1,'CYCLE':4}.get(world,1)); hist=[]
    for t in range(GEN):
        tab=table(rng,E) if world=='NEW' else fixed[np.arange(E)%len(fixed)]
        f=play(g,tab,rng,scr)-cost*g['M']; hist.append((g['M']>0).mean())
        par=np.argsort(-f)[:P//4][rng.integers(0,P//4,P)]
        g={k:v[par] for k,v in g.items()}
        for k in g:
            if k=='M': g[k]=np.clip(g[k]+rng.choice([-1,0,1],P,p=[.05,.9,.05]),0,8)
            else: g[k]=g[k]+rng.normal(0,.1,g[k].shape)*(rng.random(g[k].shape)<.3)
    home=table(rng,200) if world=='NEW' else fixed[np.arange(40)%len(fixed)]
    new=table(rng,200)
    q=lambda tb,**k:play(g,tb,rng,scr,**k).mean()
    return name,np.mean(hist[-50:]),g['M'].mean(),q(home),q(new),q(new,lesion=True)
C=[('SAME','SAME',.005,0),('CYCLE of 4','CYCLE',.005,0),('NEW','NEW',.005,0),
   ('SAME, free','SAME',0,0),('NEW, scrambled','NEW',.005,1)]
if __name__=='__main__':
    seeds=range(int(sys.argv[1]))
    with Pool() as pool: r=pool.map(run,[(*c,s) for s in seeds for c in C],chunksize=1)
    print(f"{'world':16}{'imaginers':>16}{'depth M':>9}{'home':>13}{'on NEW':>13}{'NEW, imag off':>15}")
    for c in C:
        x=np.array([i[1:] for i in r if i[0]==c[0]]); m,s=x.mean(0),x.std(0)
        print(f"{c[0]:16}{m[0]:8.2f} ±{s[0]:.2f}{m[1]:9.2f}"+''.join(f"{m[i]:8.3f}±{s[i]:.3f}" for i in (2,3,4)), 'range',x[:,0].min().round(2),x[:,0].max().round(2))
