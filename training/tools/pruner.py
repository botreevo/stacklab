# Train a pruning network (src/pruner.h) on records from src/prunedata.c, in PyTorch.
# usage: pruner.py OUT FILTERS ROWF HID SECONDS TEMPERATURE records.bin [...]
# STEPS=n fits for n steps, whatever they take, in place of SECONDS. THREADS=n uses n cores (1): the same sums, rounded differently.
# Soft cross-entropy against softmax(-regret/TEMPERATURE) over each piece's landings; reports held-out regret of the top 1, 2, 3 and 5.
import os,sys,time,math,numpy as np,torch,torch.nn as nn,torch.nn.functional as F
out,H,R,D,secs,T=sys.argv[1],*map(int,sys.argv[2:6]),float(sys.argv[6])
torch.set_num_threads(int(os.environ.get('THREADS','1')));steps=int(os.environ.get('STEPS') or 0);torch.manual_seed(1)
dt=np.dtype([('rows','<u2',20),('l','<u2'),('n','<u2'),('g','<f2',380)])
d=[np.memmap(f,dtype=dt,mode='r',shape=(os.path.getsize(f)//dt.itemsize,)) for f in sys.argv[7:]]
# whole-file tail held out: later games than anything trained on
val=np.concatenate([x[-8000:] for x in d]);ends=np.cumsum([0]+[len(x)-10000 for x in d]);N=int(ends[-1])
def pick(i): # sorted places in the files end to end, without their tails; read as needed, so the files can be larger than memory
    k=np.searchsorted(ends,i,side='right')-1;return np.concatenate([x[i[k==j]-ends[j]] for j,x in enumerate(d)])
c=[2,1,4,4,2,2,4];starts=[0]
for k in c:starts.append(starts[-1]+k*20)
assert starts[-1]==380
def batch(a):
    rows=torch.from_numpy(a['rows'].astype(np.int64));bits=(rows[:,:,None]>>torch.arange(9,-1,-1))&1
    x=torch.ones(len(a),21,12);x[:,:20,1:11]=bits.float()
    l=torch.from_numpy(a['l'].astype(np.float32));lf=torch.stack([l/130,l.clamp(max=10)/10,(l<=4).float()],1)
    return x,lf,torch.from_numpy(a['g'].astype(np.float32))
class Net(nn.Module):
    def __init__(s):
        super().__init__();s.conv=nn.Conv2d(1,H,(4,3));s.rows=nn.Linear(10*H,R);s.cols=nn.Linear(18*H,H)
        s.d1=nn.Linear(18*R+10*H+3,D);s.d2=nn.Linear(D,D);s.o=nn.Linear(D,380)
    def forward(s,x,l):
        a=F.relu(s.conv(x[:,None])) # B H 18 10
        r=F.relu(s.rows(a.permute(0,2,3,1).flatten(2))).flatten(1);k=F.relu(s.cols(a.permute(0,3,2,1).flatten(2))).flatten(1)
        h=F.relu(s.d1(torch.cat([r,k,l],1)));return s.o(h+F.relu(s.d2(h)))
def loss(z,g):
    t=0
    for i in range(7):
        q=g[:,starts[i]:starts[i+1]];m=q<0;y=z[:,starts[i]:starts[i+1]].masked_fill(m,-1e9)
        p=torch.softmax((-q/T).masked_fill(m,-1e9),1);t=t-(p*torch.log_softmax(y,1)).sum(1).mean()
    return t/7
net=Net();ema={k:v.clone() for k,v in net.state_dict().items()}
opt=torch.optim.Adam(net.parameters(),lr=2e-3);t0=time.time();step=0;B=1024
print('params',sum(p.numel() for p in net.parameters()),'boards',N,flush=True)
rng=np.random.default_rng(1);last=t0
def evaluate(sd):
    keep={k:v.clone() for k,v in net.state_dict().items()};net.load_state_dict(sd);res=[];V=[]
    with torch.no_grad():
        for i in range(0,len(val),2000):
            x,l,g=batch(val[i:i+2000]);z=net(x,l);V.append(loss(z,g).item())
            for p in range(7):
                q=g[:,starts[p]:starts[p+1]];ok=(q>=0).any(1);y=z[:,starts[p]:starts[p+1]].masked_fill(q<0,-1e9)
                o=y.argsort(1,descending=True);r=q.gather(1,o).masked_fill(y.gather(1,o)<-1e8,1e9)
                res.append(torch.stack([r[:,:k].min(1).values for k in (1,2,3,5)],1)[ok])
    net.load_state_dict(keep);r=torch.cat(res).numpy()
    return f'val {np.mean(V):.4f} '+' | '.join(f'top{k} mean {r[:,i].mean():.1f} p99 {np.percentile(r[:,i],99):.0f}' for i,k in enumerate((1,2,3,5)))
while True:
    f=step/steps if steps else (time.time()-t0)/secs
    if f>=1:break
    for q in opt.param_groups:q['lr']=2e-3*(1-.97*f)
    x,l,g=batch(pick(np.sort(rng.integers(0,N,B))));e=loss(net(x,l),g);opt.zero_grad();e.backward();opt.step();step+=1
    with torch.no_grad():
        a=min(.999,step/(step+10))
        for k,v in net.state_dict().items():ema[k].lerp_(v,1-a)
    if step%(steps//6+1)==0 if steps else time.time()-last>secs/6:
        last=time.time();print(f'{last-t0:.0f}s step {step} epoch {step*B/N:.1f} train {e.item():.4f}',evaluate(ema),flush=True)
print('final step',step,'epochs',step*B/N,evaluate(ema),flush=True)
with open(out,'wb') as f:
    np.array([H,R,D],'<i4').tofile(f)
    w=ema;w['conv.weight']=w['conv.weight'].reshape(H,12)
    for k in ('conv','rows','cols','d1','d2','o'):
        w[k+'.weight'].T.contiguous().numpy().astype('<f4').tofile(f);w[k+'.bias'].numpy().astype('<f4').tofile(f)
