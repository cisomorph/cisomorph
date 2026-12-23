"""Needs, wants, and examined wants. Quality of life starts at 0 (needs met) and drifts back to 0 as good or bad things wear off.
A want is a story: an imagined change with a promised gain. Pursuing it takes 50 ticks; only then is the real gain felt.
Own stories: two remembered experiences recombined with a spark; the most appealing of 5 is kept. Honest stories from others are
made the same way. Both are half right: real gain = promise/2 + luck. Planted stories promise more and do harm.
Examining costs time and gives a noisy taste of the real gain; the want is dropped if the taste is bad. Eating takes 10% of all time."""
import numpy as np, sys
T,WEAR=20000,2000.; rng=np.random.default_rng(int(sys.argv[1]) if len(sys.argv)>1 else 1)
def life(player,planted,noise=1.,cost=5,R=400):
    ex='unexamined' not in player; own='own only' in player
    if player=='needs only': return 0,0,0,0,0
    q,worst,tot,eff,pl=(np.zeros(R) for _ in range(5)); left=np.full(R,float(T)); mem=rng.normal(0,1,(R,10)); r=np.arange(R); kept=seen=0
    def story():
        i=rng.integers(0,10,(2,R,5)); m=(mem[r[:,None],i[0]]+mem[r[:,None],i[1]])/2+rng.normal(0,1,(R,5)); m=m.max(1)
        o=((rng.normal(0,1,(R,5))+rng.normal(0,1,(R,5)))/2+rng.normal(0,1,(R,5))).max(1); p=rng.random(R)<planted; o=o+p
        t=np.where(p,rng.normal(-1,.5,R),o/2+rng.normal(0,.7,R)); other=(rng.random(R)<.5)&(o>m)&(not own)
        return np.where(other,t,m/2+rng.normal(0,.7,R)),other&p
    while (left>0).any():
        on=left>0; g,p=story(); go=np.ones(R,bool); dt=np.zeros(R)
        if ex:
            taste=(story()[0] if player=='drops at random' else g)+rng.normal(0,noise,R); go=taste>0; dt+=cost
        dt=np.minimum((dt+50*go)/.9,left)*on; done=on&go
        tot+=q*WEAR*(1-np.exp(-dt/WEAR)); q=q*np.exp(-dt/WEAR); left-=dt
        q+=g*done; worst=np.minimum(worst,q); eff+=dt*done; pl+=dt*(done&p); mem[r[done],rng.integers(0,10,done.sum())]=g[done]; kept+=done.sum(); seen+=on.sum()
    m=tot/T; return m.mean(),m.std()/R**.5,worst.mean(),(pl/eff).mean(),kept/seen
P=['needs only','unexamined','examined','drops at random','own only, unexamined','own only, examined']
if __name__=='__main__':
    print('player;planted;noise;cost;quality;se;worst;effort_on_planted;kept')
    def show(p,f,n=1.,c=5): print(f"{p};{f};{n};{c};"+';'.join(f'{x:.3f}' for x in life(p,f,n,c)),flush=True)
    for f in (0,.2,.5,.8,1):
        for p in P: show(p,f)
    for n in (.5,2,4,8): show('examined',.5,n)
    for c in (15,50,100,200): 
        for f in (0,.5): show('examined',f,1.,c)
