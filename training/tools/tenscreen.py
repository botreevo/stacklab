"""Do counts a network can hardly make explain what it gets wrong? For src/tenscreen.c's and src/tenown.c's files (PLAN.md, "What our networks can't see")
  python3 tools/tenscreen.py DIR OWN SEEDS   DIR/N.{leaf,own,gap,names} for lots N. OWN: own for the lessons' network, or the ending of src/tenown.c's files for another one, whose values are brought to the lessons' level in each position. Lots 52 to 55 choose, 56 to 59 are the test
A small model says how much each board at the end of the look should move, in the log. A landing is worth the sum of its boards' values so moved. Learned: how much nearer the gaps between a position's landings come to the playouts', their noise taken off by their halves, as in fitted/tenleaffit.c. TEST=0: the test lots aren't read"""
import sys,os,glob,numpy as np,torch
D,OWN,seeds=sys.argv[1],sys.argv[2],int(sys.argv[3]);torch.set_num_threads(4);N=[l.strip().split(',') for l in open(sorted(glob.glob(D+'/*.names'))[0])];look=os.environ.get('TEST','1')=='1'
def load(lots):
    F,V,P,W,Y=[],[],[],[],[];base=0
    for n in lots:
        g=np.fromfile(f'{D}/{n}.gap','<f4').reshape(-1,5);v=np.fromfile(f'{D}/{n}.{OWN}','<f4').reshape(-1,49);f=np.fromfile(f'{D}/{n}.leaf','i1').reshape(-1,49,len(N));assert len(g)==len(v)==len(f);p=g[:,0].astype(int)
        k=np.bincount(p);v=v/(np.bincount(p,v.sum(1))/k)[p][:,None];F.append(f);V.append(v);P.append(p+base);W.append(g[:,1]);Y.append(g[:,2:4]);base+=p.max()+1
    F,V,P,W,Y=map(np.concatenate,(F,V,P,W,Y));return dict(f=F,v=torch.tensor(V,dtype=torch.float32),p=torch.tensor(P),w=torch.tensor(W,dtype=torch.float32),y=torch.tensor(Y,dtype=torch.float32),n=P.max()+1)
def centre(x,p,n):k=torch.bincount(p,minlength=n).float();return x-(torch.zeros(n).index_add_(0,p,x)/k)[p]
def learned(d,u): # u: a landing's value now
    w=d['w'];t=d['y'].mean(1);h=(d['y'][:,0]-d['y'][:,1])/2;a=centre(u-t,d['p'],d['n'])**2;b=centre(d['v'].sum(1)-t,d['p'],d['n'])**2;q=(w*centre(h,d['p'],d['n'])**2).sum();z=(w*b).sum()-q
    e=torch.zeros(d['n']).index_add_(0,d['p'],w*(a-b));return 100*((w*(b-a)).sum()/z).item(),100*((e**2).sum().sqrt()/z).item(),e.numpy(),z.item()
L=load(range(0,52));C=load(range(52,56));T=load(range(56,60)) if look else None
print(L['n'],'positions to learn from,',C['n'],'to choose by,',T['n'] if look else 0,'to test');G=[g for g,_ in N];groups=list(dict.fromkeys(G))
r=(L['f'][:,:,0]>0);lo=[int(L['f'][:,:,i][r].min()) for i in range(len(N))];hi=[int(L['f'][:,:,i][r].max()) for i in range(len(N))]
# each count to at most 16 steps, and one column a step
def steps(i):a,b=lo[i],hi[i];s=max(1,-(-(b-a+1)//16));return a,s,(b-a)//s+1
S=[steps(i) for i in range(len(N))]
def coded(d,use):
    f=d['f'];o=np.empty(f.shape[:2]+(len(use),),np.int16);at=1
    for j,i in enumerate(use):a,s,n=S[i];o[:,:,j]=np.clip((f[:,:,i].astype(np.int16)-a)//s,0,n-1)+at;at+=n
    o[f[:,:,0]<=0]=0;return torch.tensor(o),at # 0: the table knows it, so it isn't moved
class Small(torch.nn.Module):
    def __init__(s,k,wide):super().__init__();s.e=torch.nn.EmbeddingBag(k,wide,mode='sum',padding_idx=0);s.b=torch.nn.Parameter(torch.zeros(wide));s.h=torch.nn.Linear(wide,32);s.o=torch.nn.Linear(32,1);torch.nn.init.normal_(s.e.weight,std=.1);torch.nn.init.zeros_(s.o.weight);torch.nn.init.zeros_(s.o.bias)
    def forward(s,x):q=x.reshape(-1,x.shape[-1]).long();y=s.o(torch.relu(s.h(torch.relu(s.e(q)+s.b)))).reshape(x.shape[:2]);return y*(x[:,:,0]>0)
def value(m,x,v,b=8192):
    with torch.no_grad():return torch.cat([(v[i:i+b]*torch.exp(m(x[i:i+b]).clamp(-1,1))).sum(1) for i in range(0,len(v),b)])
def fit(use,seed,epochs=6,per=512):
    torch.manual_seed(seed);xl,k=coded(L,use);xc,_=coded(C,use);m=Small(k,64);opt=torch.optim.Adam(m.parameters(),lr=2e-3);p=L['p'];first=torch.searchsorted(p,torch.arange(L['n']+1));total=epochs*(L['n']//per);best=(-1e9,None);k=0;t=L['y'].mean(1);wm=L['w'].mean()
    for e in range(epochs):
        o=torch.randperm(L['n'])
        for i in range(L['n']//per):
            z=o[i*per:(i+1)*per];c=first[z+1]-first[z];at=torch.repeat_interleave(first[z]-torch.cumsum(c,0)+c,c)+torch.arange(int(c.sum()));q=torch.repeat_interleave(torch.arange(per),c)
            u=(L['v'][at]*torch.exp(m(xl[at]).clamp(-1,1))).sum(1);g=centre(u-t[at],q,per);loss=(L['w'][at]/wm*torch.where(g.abs()<.2,g*g,.4*g.abs()-.04)).sum()/per
            for a in opt.param_groups:a['lr']=2e-3*.5*(1+np.cos(np.pi*k/total));
            k+=1;opt.zero_grad();loss.backward();opt.step()
        s=learned(C,value(m,xc,C['v']))[0]
        if s>best[0]:best=(s,[w.detach().clone() for w in m.parameters()])
    for w,b in zip(m.parameters(),best[1]):w.data.copy_(b)
    if not look:return best[0],None
    xt,_=coded(T,use);return best[0],learned(T,value(m,xt,T['v']))
plain=[i for i,g in enumerate(G) if g=='plain'];sets=[('plain',plain)]+[('plain+'+g,plain+[i for i in range(len(N)) if G[i]==g]) for g in groups if g!='plain']+[('counts alone',[i for i in range(len(N)) if G[i]!='plain']),('everything',list(range(len(N))))]
if os.environ.get('SETS'):sets=[s for s in sets if s[0] in os.environ['SETS'].split(',')]
if os.environ.get('EACH'):sets=[('plain',plain)]+[('plain+'+N[i][1],plain+[i]) for i in range(len(N)) if G[i]!='plain']
print('counts,seed,chosen_by_learned,test_learned,test_se,over_plain,over_plain_se');base={}
for name,use in sets:
    for s in range(1,seeds+1):
        c,t=fit(use,s)
        if name=='plain':base[s]=t
        print(name,s,'%.2f'%c,*(('%.2f'%t[0],'%.2f'%t[1],'%.2f'%(t[0]-base[s][0]) if s in base else '','%.2f'%(100*((t[2]-base[s][2])**2).sum()**.5/t[3]) if s in base else '') if t else ('','','','')),sep=',',flush=True)
