"""The checks behind run-it-again.md. Each one takes a program from this folder, changes a line or two (shown below), and runs it again.
usage: python3 code/checks.py [removal] [takeoff] [protect] [notebook] [values] [primes]      (all if none named; needs g++)
Prints check, condition, number of runs, measure, value, standard error (blank where the value is a count or a median)."""
import os, subprocess, sys, tempfile, statistics as st
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path
import numpy as np
HERE,TMP=Path(__file__).parent,Path(tempfile.mkdtemp())

def changed(name,*changes):
    s=(HERE/name).read_text()
    for old,new in changes:
        assert s.count(old)==1,(name,old); s=s.replace(old,new)
    return s
def build(name,*changes):
    src=TMP/name; src.write_text(changed(name,*changes)); subprocess.run(['g++','-O2','-std=c++17','-o',src.with_suffix(''),src],check=True); return src.with_suffix('')
def run(exe,jobs):
    one=lambda j:[l.split(',') for l in subprocess.run([exe,*map(str,j)],capture_output=True,text=True,check=True).stdout.split()]
    with ThreadPoolExecutor(os.cpu_count()) as pool: return list(pool.map(one,jobs))
def say(*r): print(','.join(f'{x:.3f}' if isinstance(x,float) else str(x) for x in r),flush=True)
def mean(v): v=np.array(v,float); return float(v.mean()),float(v.std(ddof=1)/len(v)**.5)

def removal():
    """Section 2. Takes the player out, leaves pure chance in its place, and asks how much worse each world's goal is met."""
    ns={}; exec(changed('players.py',('rng=np.random.default_rng(int(sys.argv[1]) if len(sys.argv)>1 else 1)','rng=np.random.default_rng(1)')).split('marks=[')[0],ns); R,T=ns['R'],ns['T']
    def miss(p,w):
        S=np.zeros(R)
        for n in range(T):
            if n%ns['K']==0: rule=np.ones(R,int) if p=='nobody' else ns['choose'](p,S,n,w)
            S+=np.where(ns['rng'].random(R)<.5*(1+ns['bias'](rule,S,n)),1,-1)
        return ns['miss'][w](abs(S))
    alone={w:miss('nobody',w) for w in ns['miss']}
    for p in ('ant','thermostat','switcher (NEW->steer)','switcher (NEW->follow)','dice','planner','planner, scrambled'):
        for w,c in alone.items(): m=miss(p,w); say('removal',p.replace(',',';')+'; '+w,R,'closer to the goal than pure chance',float(c.mean()-m.mean()),float((c.var()/R+m.var()/R)**.5))

def takeoff():
    """Section 4. Counts needs met for the first time in a run, sets the length of new needs, and can switch competition off."""
    exe=build('loop.cpp',
        ('int solved=0; set<S> adopted;','int solved=0,first=0; set<S> adopted,ever; S needs=v[4];'),
        ('if(h)solved++; if(h||age[i]>30)','if(h){solved++; first+=ever.insert(need[i]).second;} if(h||age[i]>30)'),
        ('S z=pc()+pc();','S z; if(needs=="cut")z=pc()+pc(); else{size_t l=needs=="steady"?4+I(6):2+I(3); while(z.size()<l)z+=pc(); z.resize(l);}'),
        ('sel=cond!="no_selection";','sel=atoi(v[5]);'),
        ('%.3f,%.2f\\n"','%.3f,%.2f,%d,%.3f\\n"'), ('fitm/w,ns/w);','fitm/w,ns/w,first,[&]{double q=0;for(auto&a:A)q+=a.x/P;return q;}());'))
    label={'cut':'needs cut from pieces','steady':'needs of steady length','short':'needs of 2-4 letters'}
    for who,needs,compete,n in (('self_made','cut',1,200),('no_imagination','cut',1,200),('scrambled','cut',1,200),('self_made','steady',1,200),
                                ('no_imagination','steady',1,200),('no_imagination','short',1,200),('self_made','cut',0,40),('no_imagination','cut',0,40)):
        R=[{int(r[2]):[float(x) for x in r[3:]] for r in out} for out in run(exe,[(who,s,14,needs,compete) for s in range(1001,1001+n)])]
        late=[r[600][4]-r[300][4] for r in R]; new=[r[600][8]-r[300][8] for r in R]; up=[i for i in range(n) if late[i]>300]; short=[min(w[7] for w in r.values()) for r in R]
        c=f"{ {'self_made':'imagination','no_imagination':'no imagination'}.get(who,who)}; {label[needs]}{'' if compete else '; no competition'}"
        say('takeoff',c,n,'runs that take off',len(up),''); say('takeoff',c,n,'needs met late (median)',st.median(late),''); say('takeoff',c,n,'new needs met late (median)',st.median(new),'')
        say('takeoff',c,n,'exploring rate at the end',*mean([r[600][9] for r in R])); say('takeoff',c,n,'length of needs at the end',*mean([r[600][7] for r in R])); say('takeoff',c,n,'length of needs at their shortest (median)',st.median(short),'')
        if up: say('takeoff',c+'; takeoffs only',len(up),'new needs met late (median)',st.median([new[i] for i in up]),''); say('takeoff',c+'; takeoffs only',len(up),'share of needs met late that are new',sum(new[i] for i in up)/sum(late[i] for i in up),'')
        if up: say('takeoff',c+'; takeoffs only',len(up),'length of needs at their shortest (median)',st.median([short[i] for i in up]),'')

def protect():
    """Section 5. Groups where everyone (web), no one (fashion) or half (mixed) protects foundations. Children keep their parent's way."""
    exe=build('web.cpp',('x.w=(pol=="web"||pol=="scrambled")?1:0;','x.w=(pol=="web"||pol=="scrambled")?1:pol=="mixed"?(&x-&p[0])%2:0;'))
    for exact,stored in ((.95,0),(.95,.5),(.95,.9),(.95,1),(.6,0),(.8,0),(.9,0),(.99,0),(1,0)):
        G={p:run(exe,[(p,exact,1,s,8,stored,400,200) for s in range(1001,1151)]) for p in ('fashion','web','scrambled','random','mixed')}
        pay={p:mean([r[0][11] for r in G[p]]) for p in G}; c=f'copying {exact:.0%} accurate; {stored:.0%} stored outside'
        for p,l in (('fashion','no one protects'),('web','everyone protects'),('scrambled','everyone protects the wrong things'),('random','everyone forgets at random')): say('protect',f'{c}; {l}',150,'payoff',*pay[p])
        a,b=pay['web'],pay['fashion']; say('protect',c,150,'gain if everyone protects',a[0]/b[0]-1,a[0]/b[0]*((a[1]/a[0])**2+(b[1]/b[0])**2)**.5)
        say('protect',f'{c}; half protect at first',150,'share protecting at the end',*mean([r[0][13] for r in G['mixed']]))
        say('protect',f'{c}; half protect at first',150,'runs where the protectors die out',sum(float(r[0][13])==0 for r in G['mixed']),'')

def notebook():
    """Section 6. In 'both apart' the exploring half looks only among the ideas it found itself."""
    exe=build('explore.cpp',('string m=pl=="both"?(n%2?"need":"different"):pl;','string m=pl=="both"||pl=="apart"?(n%2?"need":"different"):pl; bool own=pl=="apart"&&n%2==0;'),
        ('for(int n=0;n<N;n++){ int b=-1;','vector<int> mine={0}; for(int n=0;n<N;n++){ int b=-1;'),
        ('else for(int j=0;j<8;j++){int i=rg()%k.size(); double sc;','else for(int j=0;j<8;j++){int i=own?mine[rg()%mine.size()]:rg()%k.size(); double sc;'),
        ('k.push_back(p); if(q)','k.push_back(p); if(own)mine.push_back(k.size()-1); if(q)'))
    for who,tries,l in (('different',4000,'explorer alone; half the attempts'),('both',8000,'need and explorer; shared memory'),('apart',8000,'need and explorer; explorer keeps its own')):
        p=sum(float(r[0][2]) for r in run(exe,[('trap',who,s,tries,20) for s in range(101,113)]))/12; say('notebook',l,240,'reached the goal',p,(p*(1-p)/240)**.5)

def values():
    """Section 8, fixed nature. Same program, but every aspect starts with at least this much value."""
    for floor,who,l in ((0,'questions','starts valuing two aspects; questions'),(.05,'questions','starts with a little value on everything; questions'),(1,'keeps','values everything equally; keeps'),
                        (1,'questions','values everything equally; questions'),(0,'questions+tries','starts valuing two aspects; questions and tries')):
        ns={'__name__':''}; exec(changed('better.py',('w=unit(w); w0=w.copy()',f'w=unit(np.maximum(w,{floor})); w0=w.copy()')),ns); r=ns['lives'](who,0,seed=11)
        say('values',l,800,'as it feels',float(r[1]),float(r[2])); say('values',l,400,'how alike two lives end up',float(r[4]),'')

def primes():
    """Section 1. Keeps how common primes are near n (chance 1/log n) but scrambles where they fall. Same windows as surprise.py, which prints the real ones."""
    rng=np.random.default_rng(1); M,R,C=10**8,20,2*10**6; lows=np.arange(3,8,.5); xs=[np.floor(np.logspace(a,a+.5,4000)).astype(int) for a in lows]
    marks=np.unique(np.concatenate(xs)); err=np.zeros((R,len(marks))); s=np.zeros(R)
    for a in range(3,M+1,C):
        n=np.arange(a,min(a+C,M+1)); ln=np.log(n); here=(marks>=n[0])&(marks<=n[-1]); at=marks[here]-a
        for r in range(R): c=np.cumsum(np.where(rng.random(len(n))*ln<1,ln,0)-1)+s[r]; err[r,here]=c[at]; s[r]=c[-1]
    for a,x in zip(lows,xs): v=np.sqrt(np.mean(err[:,np.searchsorted(marks,x)]**2/x)); say('primes',f'scrambled primes; x~10^{a+.25:.2f}',R,'rms error/sqrt(x)',float(v),''); say('primes',f'theory for scrambled primes; x~10^{a+.25:.2f}','','rms error/sqrt(x)',float((np.log(10)*(a+.25)-2)**.5),'')

if __name__=='__main__':
    print('check,condition,runs,measure,value,se')
    for name in sys.argv[1:] or ['removal','takeoff','protect','notebook','values','primes']: globals()[name]()
