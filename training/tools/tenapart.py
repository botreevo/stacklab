"""How well do networks tell landings apart? The chance their favourite landing gives up, judged by a network that isn't among them, searching four pieces ahead. From training/.
  python3 tools/tenapart.py picks OUT PASS...        every landing among any candidate's best four, for `tentime judge`. PASS: `tenrival landings` with NAME,NAME,... of its four columns after an =
  python3 tools/tenapart.py read OUT.csv KINDS JUDGED PASS...
Boards whose best is under a chance of 1e-4 (x 12.25) by the judge are left out. lost: the share of the best chance given up by the favourite, mean over boards, each board alike, and weighted by its chance. order: how often, of two landings a factor of 1.1 or more apart by the judge, the candidate has them the right way round.
slope and spread: ln of a landing's chance over the best's by the candidate against the same by the judge, for landings within a tenth of the best: 1 is the right size, and the typical error left. A mistake is a landing under three quarters of the best: missed, and false alarms"""
import sys,csv,numpy as np
def passes(L):
    X={};keys=None
    for a in L:
        f,names=a.split('=');d=np.loadtxt(f,delimiter=',',skiprows=1);k=d[:,:2].astype(int);assert keys is None or (keys==k).all();keys=k
        for i,n in enumerate(names.split(',')):
            if n!='-':X.setdefault(n,d[:,2+i])
    return keys,X
if sys.argv[1]=='picks':
    k,X=passes(sys.argv[3:]);o=open(sys.argv[2],'w');b=np.r_[np.flatnonzero(np.r_[True,np.diff(k[:,0])>0]),len(k)];rows=[]
    for s,e in zip(b[:-1],b[1:]):
        c=set()
        for v in X.values():c|=set(j for j in np.argsort(-v[s:e])[:4] if v[s+j]>0)
        c=sorted(c)
        if len(c)>1:rows.append((k[s,0],c))
    w=max(len(c) for _,c in rows);o.write('board,left,count,chance'+''.join(f',p{i},p{i}_ms' for i in range(w))+'\n')
    for g,c in rows:o.write(f'{g},0,0,0'+''.join(f',{j},0' for j in c+[c[0]]*(w-len(c)))+'\n')
    print(len(rows),'boards,',sum(len(c) for _,c in rows),'landings, most',w)
else:
    k,X=passes(sys.argv[5:]);kind=[l.strip() for l in open(sys.argv[3])];at=np.r_[np.flatnonzero(np.r_[True,np.diff(k[:,0])>0]),len(k)];P={int(r[0]):[int(v) for v in r[4::2]] for r in list(csv.reader(open(sys.argv[2]+'.picks')))[1:]};S={}
    for r in list(csv.reader(open(sys.argv[4])))[1:]:
        g=int(r[0]);S[g]={j:12.25*float(v) for j,v in zip(P[g],r[1:])}
    out=[['boards','claims','number','lost_percent','se','lost_weighted_percent','se','order_right_percent','slope','spread','mistakes_missed_percent','false_alarms_percent']];K=sorted(set(kind),key=kind.index)
    start={k[s,0]:s for s in at[:-1]};L={}
    for g,v in S.items():
        if max(v.values())<1e-4:continue
        J=np.array(sorted(v));q=np.array([v[j] for j in J]);top=q.max()
        for n,x in X.items():
            c=x[start[g]+J];l=1-q[c.argmax()]/top;i,j=np.triu_indices(len(q),1);far=np.abs(np.log(np.maximum(q[i],1e-9)/np.maximum(q[j],1e-9)))>np.log(1.1);ok=((c[i]-c[j])*(q[i]-q[j])>0)[far]
            # against the landing each itself likes best
            near=(q>.1*top)&(q<top);a=np.log(np.maximum(c[near],1e-9)/max(c[q.argmax()],1e-9)).clip(-5,5);b=np.log(q[near]/top);m=q<.75*top;w=c<.75*c.max();L.setdefault((kind[g],n),[]).append((l,top,ok.sum(),far.sum(),(a*b).sum(),(b*b).sum(),(a*a).sum(),near.sum(),(m&~w).sum(),m.sum(),(~m&w).sum(),(~m).sum()))
    for t in K+['all']:
        for n in X:
            v=np.array([z for y in (K if t=='all' else [t]) for z in L.get((y,n),[])]);l,p=v[:,0],v[:,1];s=v.sum(0);wt=(l*p).sum()/p.sum();sl=s[4]/s[5];out.append([t,n,len(v)]+['%.3f'%z for z in(100*l.mean(),100*l.std()/len(l)**.5,100*wt,100*(((l-wt)*p)**2).sum()**.5/p.sum(),100*s[2]/s[3],sl,max(0,(s[6]-sl*s[4])/s[7])**.5,100*s[8]/s[9],100*s[10]/s[11])]);print(*out[-1])
    # differences between candidates on the same boards, as shares of the chance
    for t in K+['all']:
        z=lambda n:np.array([u for y in (K if t=='all' else [t]) for u in L[(y,n)]])
        for n in X:
            if n!='ak':d=(z(n)[:,0]-z('ak')[:,0]);p=z('ak')[:,1];w=(d*p).sum()/p.sum();print(t,n,'gives up more than ak: %+.3f +- %.3f, weighted %+.3f +- %.3f'%(100*d.mean(),100*d.std()/len(d)**.5,100*w,100*(((d-w)*p)**2).sum()**.5/p.sum()));out.append([t,n+' less ak',len(d),'%.3f'%(100*d.mean()),'%.3f'%(100*d.std()/len(d)**.5),'%.3f'%(100*w),'%.3f'%(100*(((d-w)*p)**2).sum()**.5/p.sum())])
    csv.writer(open(sys.argv[2],'w'),lineterminator='\n').writerows(out)
