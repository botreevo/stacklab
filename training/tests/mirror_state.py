"""tools/mirror_state.py on states with and without a running average. usage: mirror_state.py TRAIN TRAIN_AVERAGE MIRRORED [WIDTH ROWF COLF HID [ATTENTION KNOWS HEADS WORK]]"""
import subprocess,sys,tempfile
from pathlib import Path
tool=Path(__file__).parent.parent/'tools/mirror_state.py';SHAPE=sys.argv[4:12] or ['16','24','16','64'];H,R,C,D=map(int,SHAPE[:4])
N=4*(13*H+(10*H+1)*R+(18*H+1)*C+(18*R+10*C+16)*D+(D+1)*D+2*(D+1))
if len(SHAPE)>4:L,E,W,M=map(int,SHAPE[4:]);N=4*(13*H+(10*H+1)*R+(18*H+1)*C+(3*R+C+16+16)*E+L*(4*E*E+W*256+(E+1)*M+M*E)+(16*E+16)*D+2*(D+1))
def turn(a,b,*more):return subprocess.run([sys.executable,tool,a,b,*SHAPE,*more],stdout=subprocess.DEVNULL).returncode
for k,train in enumerate(sys.argv[1:3]):
    train=Path(train).resolve();d=Path(tempfile.mkdtemp());subprocess.run([train,'1','12'],cwd=d,check=True,stdout=subprocess.DEVNULL)
    s=(d/'state.bin').read_bytes();assert turn(d/'state.bin',d/'m.bin')==0 and turn(d/'m.bin',d/'back.bin')==0
    m=(d/'m.bin').read_bytes();assert m!=s and (d/'back.bin').read_bytes()==s,'mirroring twice must give back the file'
    at=[0,N,2*N,3*N]+([len(s)-N] if k else []) # network, slow copy, Adam's averages (turned as networks), running average
    if k:assert len((d/'model-12.bin').read_bytes())==N and s[-N:]==(d/'model-12.bin').read_bytes()!=s[N:2*N],'the average is not where it should be'
    pairs=[]
    for i in at:
        for x,name in((s,'a'),(m,'b')):p=d/f'{name}{i}.bin';p.write_bytes(x[i:i+N]);pairs.append(p)
    subprocess.run([Path(sys.argv[3]).resolve(),'-']+pairs[:4]+pairs[8:],check=True)
    assert turn(d/'state.bin',d/'no.bin','--if-left')==3 and not (d/'no.bin').exists(),'a new network has not settled'
    # the mirrored state must load, and train on
    (d/'on').mkdir();(d/'on/training.csv').write_bytes((d/'training.csv').read_bytes());subprocess.run([train,'--resume','../m.bin','16'],cwd=d/'on',check=True,stdout=subprocess.DEVNULL)
print('mirrored states: turned twice they are the same bytes, values match on turned boards, and they train on')
