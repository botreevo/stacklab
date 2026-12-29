"""Test boards for the co-op network. From training/app/coop: python3 boards.py BOARDS.txt PACKED.npz > boards.json     BOARDS.txt: to go, rows. PACKED.npz: the packed file's weights by layer"""
import json,sys
import numpy as np
sys.path.insert(0,'..')
from export import read,walled,forward
from coopnet import heads
def mirrored(r):return ''.join('%03x'%int(f'{int(r[3*y:3*y+3],16):010b}'[::-1],2) for y in range(20))
H,_,share,flat=heads('needs.f64');full=read('coop-value.weights');z=np.load(sys.argv[2]);q=[np.array(x,'f4') for x in full]
q[0]=z['conv'][:12].reshape(4,3,16)[:,::-1].reshape(q[0].shape);q[1]=z['conv'][12];q[2]=z['row'][:160].reshape(10,384)[::-1].reshape(q[2].shape);q[3]=z['row'][160];q[4]=z['col'][:288].reshape(q[4].shape);q[5]=z['col'][288]
d=z['dense'];q[6]=np.concatenate([d[:432],d[432:592].reshape(10,16,64)[::-1].reshape(160,64),d[592:607]]);q[7]=d[607];q[8]=z['res'][:64];q[9]=z['res'][64];o=np.concatenate([z[f'out{k}'] for k in range(2+H)],1);q[10]=o[:64];q[11]=o[64]
def says(w,rows,go):
    o=forward(w,walled(rows),np.zeros(15),.05);v=(1000*o[0]-772496*np.exp(min(o[1],0)))/1200;return o,v,max(1,flat[go]+sum(share[h][go]*o[2+h] for h in range(H)))
def one(rows,go):
    r={'to_go':go,'rows':rows}
    for name,w in (('packed',q),('full',full)):
        a,b=says(w,rows,go),says(w,mirrored(rows),go);m=int(b[1]>a[1]);r[name]={'outputs':[round(float(x),5) for x in a[0]],'outputs_mirrored':[round(float(x),5) for x in b[0]],'worth':round(float(a[1]),4),'worth_mirrored':round(float(b[1]),4),'read_mirrored':m,'pieces_needed':round(float((a,b)[m][2]),3)}
    return r
E='0'*60;out={'boards':[one(l.split()[1],int(l.split()[0])) for l in open(sys.argv[1])],'empty_board_needs':{str(k):one(E,k)['packed']['pieces_needed'] for k in (1,5,10,11,15,20,25,30,50,75,100)}}
print(json.dumps(out,indent=1))
