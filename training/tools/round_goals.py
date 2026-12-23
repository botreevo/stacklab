"""round_goals.py: the networks for n or more Tetrises with their weights in 16 or 8 bits.
usage: python3 tools/round_goals.py pack KIND BITS MODEL PACKED OUT     KIND goals, ten or chances (goals-pair-chances.f32). OUT: the rounded weights as
         32-bit floats again, in MODEL's own form for the C programs; PACKED: the small file, which holds the same numbers
       python3 tools/round_goals.py moved BOARDS MODEL CHANCES ROUNDED ROUNDED_CHANCES     how far the shown chances move on the same boards (BOARDS= of src/goals.c)
BITS is 16, 8 or mixed. 8 bits: each output of a layer has a scale of its own, its largest weight / 127. The inputs for the pieces left get a second one. The constants of a
layer stay in 32 bits. A packed file has the constants and scales, then the small numbers, layer by layer. 16 bits: half precision, all of it.
Mixed: 8 bits, but 16 for the layers that move the chances most, the last sums (residual) and all outputs. In the file those come between the two."""
import sys,numpy as np
H,R,C,D=16,24,16,64;SEEN=18*R+10*C
def layers(kind): # (inputs, outputs, inputs of a second kind at the end); one more row of constants each
    if kind=='chances':return [(64,10,0)]*21
    return [(12,H,0),(10*H,R,0),(18*H,C,0),(SEEN,D,15),(D,D,0)]+([(D,10,0)] if kind=='goals' else [(D,1,0)])
def split(kind,w): # layers as (inputs+1, outputs), the constants last, and where they go in the file
    at=0;out=[]
    if kind=='chances':
        w=w.reshape(21,10,65);return [w[j].T.copy() for j in range(21)]
    for n,(i,o,t) in enumerate(layers(kind)):
        if n==5 and kind=='goals':at+=130 # two outputs nothing uses
        k=i+t+1;out.append(w[at:at+k*o].reshape(k,o).copy());at+=k*o
    assert at+(65 if kind=='ten' else 0)==len(w),(at,len(w));return out
def join(kind,L,w):
    if kind=='chances':return np.stack([l.T for l in L]).astype('<f4').ravel()
    w=w.copy();at=0
    for n,l in enumerate(L):
        if n==5 and kind=='goals':at+=130
        w[at:at+l.size]=l.ravel();at+=l.size
    return w
def rounded(kind,bits,w):
    if bits=='16':L=[l.astype('<f2') for l in split(kind,w)];return [l.astype('<f4') for l in L],b''.join(l.tobytes() for l in L)
    big=[];half=[];small=[];new=[]
    for at,(l,(i,o,t)) in enumerate(zip(split(kind,w),layers(kind))):
        if bits=='mixed' and (at>=4 or kind=='chances'):half.append(l.astype('<f2'));new.append(half[-1].astype('<f4'));continue
        n=l.copy();big.append(l[-1])
        for a,b in ((0,i),(i,i+t)):
            if a==b:continue
            s=(np.abs(l[a:b]).max(0)/127).astype('<f4');q=np.where(s>0,np.rint(l[a:b]/np.where(s>0,s,1)),0).astype('i1');n[a:b]=q*s;big.append(s);small.append(q)
        new.append(n)
    return new,b''.join(x.astype('<f4').tobytes() for x in big)+b''.join(x.tobytes() for x in half)+b''.join(x.tobytes() for x in small)
def sums(w,rows,left): # the network's last sums for boards given as BOARDS has them
    K,Rw,Cw,De,Re=split('goals',w)[:5];b=np.ones((len(rows),21,12),'f4');b[:,:20,1:11]=(rows[:,:,None]>>np.arange(10))&1;leak=lambda x:np.where(x>0,x,.05*x)
    # a window's bit is 3 x its row + its column from the right, as (row >> x & 7) in src/spatial.h
    f=np.zeros((len(b),18,10,H),'f4')+K[12];b=b[:,:,::-1]
    for y in range(4):
        for x in range(3):f+=b[:,y:y+18,x:x+10,None]*K[3*y+x]
    f=leak(f);r=leak(f.reshape(len(b),18,-1)@Rw[:-1]+Rw[-1]);c=leak(f.transpose(0,2,1,3).reshape(len(b),10,-1)@Cw[:-1]+Cw[-1])
    k=np.arange(14);n=left[:,None].astype('f8');t=np.exp(-.5*(k-13*np.log1p(n)/np.log1p(340))**2);x=np.concatenate([r.reshape(len(b),-1),c.reshape(len(b),-1),t,n/340,np.ones_like(n)],1).astype('f4')
    h=leak(x@De);return h+leak(h@Re[:-1]+Re[-1])
sq=lambda x:1/(1+np.exp(-np.clip(x,-30,30)))
if __name__=='__main__':
    if sys.argv[1]=='pack':
        kind,bits,model,packed,out=sys.argv[2:];w=np.fromfile(model,'<f4');L,b=rounded(kind,bits,w);open(packed,'wb').write(b);join(kind,L,w).tofile(out);print(kind,bits,'bits:',len(b),'bytes')
    else:
        B=np.fromfile(sys.argv[2],np.dtype([('rows','<u2',20),('left','u1'),('made','u1'),('final','u1'),('topped','u1'),('goal','<f4'),('game','<u4')]));B=B[(B['left']>1)&(B['made']<B['goal'])];k=B['goal'].astype(int)-B['made'];cells=np.unpackbits(B['rows'].view('u1').reshape(len(B),-1),axis=1).sum(1);B,k=[x[k<=np.minimum(B['left'],(cells+4*B['left'].astype(int))//40)] for x in (B,k)]
        p=[]
        for m,c in (sys.argv[3:5],sys.argv[5:7]):
            s=np.concatenate([sums(np.fromfile(m,'<f4'),B['rows'][i:i+4000].astype(int),B['left'][i:i+4000]) for i in range(0,len(B),4000)]);W=np.fromfile(c,'<f4').reshape(21,10,65)[k];p.append(sq((s*W[np.arange(len(k)),k-1,:64]).sum(1)+W[np.arange(len(k)),k-1,64]))
        d=100*(p[1]-p[0]);print(f'{len(d)} boards: mean {d.mean():+.3f} points, typical size {np.sqrt((d*d).mean()):.3f}, 99 in 100 within {np.quantile(abs(d),.99):.3f}, most {abs(d).max():.3f}')
