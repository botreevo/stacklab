"""Refit a race network's survival output to a dial's chance of dying, everything else frozen.

usage: python tools/riskhead.py DIR MODEL OUT      (needs torch)

DIR holds train.f, test.f (features) and train.dial, test.dial (labels), all from src/alive.c with the same games and SPREAD, built for
MODEL and for the dial. The output is the chance of living and the labels are of dying, so the fitted weights go in with their signs turned."""
import numpy as np, torch, sys
P=sys.argv[1]+'/'; torch.set_num_threads(1); torch.manual_seed(1)
def get(n):
    y=np.loadtxt(P+n+'.dial',delimiter=',',skiprows=1); x=np.fromfile(P+n+'.f',dtype=np.float32).reshape(-1,64); assert len(x)==len(y); return torch.tensor(x),torch.tensor(np.clip(y[:,4],1e-6,1),dtype=torch.float32),y
X,Y,_=get('train'); x,y,raw=get('test'); print(len(X),len(x),'label quantiles',np.quantile(raw[:,4],[.01,.1,.5,.9,.95,.99]))
m,s=X.mean(0),X.std(0)+1e-6
def report(name,p):
    for cap in(.03,.1,1.01):
        k=y<cap; e=(p-y)[k]; print(f'  {name} labels<{cap}: rmse {e.pow(2).mean()**.5:.5f} spread of labels {y[k].std():.5f} corr {np.corrcoef(p[k],y[k])[0,1]:.3f}')
def fit(net,loss,name,steps=3000):
    o=torch.optim.Adam(net.parameters(),lr=.01)
    for t in range(steps):
        for g in o.param_groups: g['lr']=.01*(1-t/steps)
        i=torch.randint(len(X),(4096,)); z=net((X[i]-m)/s)[:,0]; l=loss(z,Y[i]); o.zero_grad(); l.backward(); o.step()
    with torch.no_grad(): p=torch.sigmoid(net((x-m)/s)[:,0]); report(name,p)
    return net
ce=lambda z,y:torch.nn.functional.binary_cross_entropy_with_logits(z,y)
se=lambda z,y:((torch.sigmoid(z)-y)**2/(.01+y)).mean()
L=lambda:torch.nn.Linear(64,1); M=lambda:torch.nn.Sequential(torch.nn.Linear(64,64),torch.nn.LeakyReLU(.05),torch.nn.Linear(64,1))
def start(n):
    l=n if isinstance(n,torch.nn.Linear) else n[-1]; torch.nn.init.constant_(l.bias,-4.5); return n
a=fit(start(L()),ce,'linear ce'); b_=fit(start(L()),se,'linear rel-se'); fit(start(M()),se,'mlp rel-se')
b=bytearray(open(sys.argv[2],'rb').read()); w=np.append((b_.weight[0].detach()/s).numpy(),(b_.bias[0]-(b_.weight[0]*m/s).sum()).detach().numpy())
b[-260:]=(-w.astype(np.float32)).tobytes(); open(sys.argv[3],'wb').write(b) # the last 65 floats of the network
