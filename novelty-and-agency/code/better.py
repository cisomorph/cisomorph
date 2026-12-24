"""What happens when a player can change its own idea of "better"?
Life has 6 aspects. Effort a (sums to 1) gives x_k = r_k sqrt(a_k). Values w say what counts as better; the effort that is best by w
is a_k ~ (w_k r_k)^2. How life feels is y = h.x + noise, where h is the player's nature, which it cannot see.
kappa: how fast living shapes nature (0 = fixed). Each life is lived twice from the same nature and talents, with different starting
values, to see whether the two end up valuing the same things.
Players: keeps (values never change) | drifts (values wander) | suits itself (comes to value what it has)
         questions (learns from how life feels) | questions+tries (same, but 1 period in 10 goes to a random aspect)"""
import numpy as np, sys
K,T,NOISE=6,2000,.3
unit=lambda v:v/np.linalg.norm(v,axis=-1,keepdims=True)
def lives(player,kappa,R=400,tries=.1,seed=1):
    rng=np.random.default_rng([seed,int(kappa*1e6)]); n=2*R
    r=np.repeat(rng.uniform(.5,1.5,(R,K)),2,0); h=np.repeat(unit(abs(rng.normal(size=(R,K)))),2,0); h0=h.copy()
    w=np.zeros((n,K)); idx=rng.random((n,K)).argsort(1)[:,:2]; np.put_along_axis(w,idx,rng.uniform(.3,1,(n,2)),1); w=unit(w); w0=w.copy()
    P=np.tile(np.eye(K)*1.,(n,1,1)); est=w.copy(); own=np.zeros(n); felt=np.zeros(n); start=np.zeros(n); c=0
    for t in range(T):
        a=(w*r)**2; a/=a.sum(1,keepdims=True)
        if player=='questions+tries':
            go=rng.random(n)<tries; a[go]=np.eye(K)[rng.integers(0,K,go.sum())]
        x=r*np.sqrt(a); y=(h*x).sum(1)+rng.normal(0,NOISE,n)
        if t>=T-500:
            best=lambda v:np.linalg.norm(v*r,axis=1)          # the most any effort could give, judged by v
            own+=(w*x).sum(1)/best(w); felt+=(h*x).sum(1)/best(h); start+=(w0*x).sum(1)/best(w0); c+=1
        if player=='drifts': w=unit(abs(w+rng.normal(0,.03,w.shape)))
        elif player=='suits itself': w=unit(w+.01*x)
        elif player.startswith('questions'):                   # least squares, slowly forgetting old experience
            f=.995; Px=np.einsum('nij,nj->ni',P,x); g=Px/(f+(x*Px).sum(1))[:,None]
            est=est+g*(y-(est*x).sum(1))[:,None]; P=np.minimum((P-np.einsum('ni,nj->nij',g,Px))/f,10)
            w=unit(np.maximum(est,0)+1e-9)
        if kappa: h=unit((1-kappa)*h+kappa*unit(x))
    tw=(w[::2]*w[1::2]).sum(1); f=felt/c; fm=f.reshape(-1,2).mean(1)
    return own.mean()/c,f.mean(),fm.std()/R**.5,start.mean()/c,tw.mean(),(h*h0).sum(1).mean()
if __name__=='__main__':
    print('player,kappa,by_own_values,as_it_feels,se,by_starting_values,twins_agree,nature_kept')
    s=int(sys.argv[1]) if len(sys.argv)>1 else 1
    for k in (0,.0003,.001,.003,.01):
        for p in ('keeps','drifts','suits itself','questions','questions+tries'): print(f"{p},{k},"+','.join(f'{v:.3f}' for v in lives(p,k,seed=s)),flush=True)
