# After early luck is settled, each history follows dz/dL = nu z/((nu+1)z+rho) - z, z=D/n, L=ln n. Follow it far out.
import numpy as np
rng=np.random.default_rng(3); rho=4
for nu in (3,5,6):
    R=40000; D=np.zeros(R)
    for n in range(20000): D+=rng.random(R)<(1+nu*D)/(1+(nu+1)*D+rho*n)
    z=D/20000; L=np.log(20000); h=.02; f=lambda z:nu*z/((nu+1)*z+rho)-z; out=[]; nxt=5
    # track gap from fixed point for precision
    while nxt<=40:
        while L<nxt*np.log(10):
            a=f(z);b=f(z+h/2*a);c=f(z+h/2*b);d=f(z+h*c); z=z+h/6*(a+2*b+2*c+d); L+=h
        out.append((nxt,L+np.log(z.mean()),L+np.log(z.std()))); nxt+=5 if nxt<20 else 20
    print(nu,'long-run formula %.3f'%(1 if nu<=rho else max(.5,rho/nu)),[(f"1e{b[0]}",round((b[2]-a[2])/(b[1]-a[1]),3)) for a,b in zip(out,out[1:])])
