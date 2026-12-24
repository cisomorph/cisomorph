"""Run it again: two histories in one world. What comes back, and for whom?
Things are made by joining two known things. A join works with chance .2; depth is the number of distinct building steps.
Each turn an explorer looks at L joins it has not tried and makes the one whose halves it likes best (L=1: no likes, pure chance).
Nature's answer to a join is drawn the first time anyone tries it. If the second history gets the same answers, everything was
there all along; if it gets fresh ones, it was made when asked. The first history runs the same lines either way.
args: seed [L ...].  Prints, by depth, the share of the first history's things that the second history makes again."""
import random, sys
BASE,TRIES,WORLDS=6,1000,500
BINS=[(1,1),(2,2),(3,3),(4,4),(5,5),(6,7),(8,10),(11,15),(16,9999)]

def history(rng,L,ids,steps,works,likes):
    have=list(range(BASE)); tried=set()
    for z in have: likes.setdefault(z,rng.random())
    for _ in range(TRIES):
        look=[tuple(sorted((rng.choice(have),rng.choice(have)))) for _ in range(L)]
        look=[p for p in look if p not in tried]
        if not look: continue
        pair=max(look,key=lambda p:likes[p[0]]+likes[p[1]]); tried.add(pair)
        if pair not in works: works[pair]=rng.random()<.2
        if works[pair]:
            z=ids.setdefault(pair,BASE+len(ids)); have.append(z)         # the same join is the same thing in every history
            steps[z]=steps[pair[0]]|steps[pair[1]]|1<<z                  # everything it rests on, itself included
            likes.setdefault(z,rng.random())
    return set(have[BASE:])

def compare(rng,L):
    made=[0]*len(BINS); back={n:[0]*len(BINS) for n in ('you again','someone else','you again (made when asked)')}; size=[]
    for _ in range(WORLDS):
        ids,steps,works,mine={},dict.fromkeys(range(BASE),0),{},{}
        first=history(rng,L,ids,steps,works,mine); size.append(len(first))
        second=[history(rng,L,ids,steps,w,l) for w,l in ((works,mine),(works,{}),({},mine))]
        for z in first:
            b=next(k for k,(lo,hi) in enumerate(BINS) if lo<=steps[z].bit_count()<=hi); made[b]+=1
            for n,h in zip(back,second): back[n][b]+=z in h
    return made,back,size

if __name__=='__main__':
    seed,*Ls=map(int,sys.argv[1:] or [1]); rng=random.Random(seed)
    print('L,second history,'+','.join(f'depth {a}' if a==b else f'depth {a}-{b}' if b<9999 else f'depth {a}+' for a,b in BINS))
    for L in Ls or (1,4,16):
        made,back,size=compare(rng,L); m=sum(size)/WORLDS
        print(f'{L},things made in the first: {m:.0f} per history +- {(sum((s-m)**2 for s in size)/WORLDS)**.5:.0f},'+','.join(map(str,made)))
        for n in back: print(f'{L},{n},'+','.join(f'{b/max(a,1):.3f}' for a,b in zip(made,back[n])),flush=True)
