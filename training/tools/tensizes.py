# python3 tools/tensizes.py TABLE OUT.csv: how small the table of exact chances of a perfect ten's last Tetris could be, by pieces to come. Live boards only, one of each mirror pair, sorted with the differences in Rice codes (memory, with an index entry for 64 boards) or bytes and xz (download), chances in a byte on a logarithmic scale
import numpy as np,lzma,csv,sys
R=np.dtype([('lo','<u8'),('hi','<u8'),('p','<f4'),('e','<f4')])
rev=np.array([int(f'{i:010b}'[::-1],2) for i in range(1024)],np.uint64)
f=open(sys.argv[1],'rb');rows=[]
for k in range(1,11):
    c=np.fromfile(f,'<u8',1)[0];r=np.fromfile(f,R,int(c));assert not (r['hi']>>np.uint64(0)).any() if k<11 else 1
    r=r[r['p']>0];a=r['lo'];m=sum(rev[(a>>np.uint64(10*y)&np.uint64(1023)).astype(int)]<<np.uint64(10*y) for y in range(4))
    keep=a<=m;key=a[keep];v=r['p'][keep].astype(float);n=len(key)
    # rows from the top one down as the key's high bits: near boards share more
    best=None
    for name,K in (('floor low',key),('floor high',sum((key>>np.uint64(10*y)&np.uint64(1023))<<np.uint64(10*(3-y)) for y in range(4)))):
        o=np.argsort(K);s=K[o];d=np.diff(s,prepend=np.uint64(0)).astype(np.int64)
        d=np.maximum(d-1,0);b=min(((d>>j).sum()+n*(1+j))/n for j in range(0,34))
        # exp-Golomb style: bit length in a nibble-ish code
        e=min((np.floor(np.log2((d>>j)+1))*2+1+j).mean() for j in range(0,30));bits=min(b,e)
        if best is None or bits<best[0]:best=(bits,name,o,d)
    bits,name,o,d=best;q=v[o]
    u=len(np.unique(q));lo,hi=np.log(q.min()),np.log(q.max())
    lv=np.zeros(n,np.uint8) if hi==lo else np.round((np.log(q)-lo)/(hi-lo)*255).astype(np.uint8);err=0 if hi==lo else (np.exp((hi-lo)/510)-1)*100
    def packed(x):
        out=[];x=x.copy();planes=[]
        for j in range(5):planes.append((x>>(8*j)&255).astype(np.uint8).tobytes())
        return len(lzma.compress(b''.join(planes),preset=6))
    # varint
    def varint(x):
        w=np.zeros((len(x),6),np.uint8);l=np.maximum(1,-(-(np.floor(np.log2(np.maximum(x,1))).astype(int)+1)//7))
        for j in range(6):w[:,j]=(x>>(7*j)&127)|((l>j+1)<<7)
        return w[np.arange(6)[None]<l[:,None]].tobytes()
    vi=varint(d);kx=min(len(lzma.compress(vi,preset=6)),packed(d));cx=len(lzma.compress(lv.tobytes(),preset=6));bx=len(lzma.compress(((lv.astype(int)+8)//17).astype(np.uint8).tobytes(),preset=6))
    index=n/64*8
    row=dict(to_come=k,live=len(a),mirrored=n,key_bits=round(bits,2),order=name,different_chances=u,byte_error_pct=round(err,2),memory_kb=round((n*(bits+8)/8+index)/1e3,1),raw24_kb=round(int(c)*24/1e3),down_keys_kb=round(kx/1e3,1),down_chances_kb=round(cx/1e3,1),down_chances_4bit_kb=round(bx/1e3,1));rows.append(row);print(row,flush=True)
with open(sys.argv[2],'w') as g:w=csv.DictWriter(g,rows[0]);w.writeheader();w.writerows(rows)
