"""part.py OUT GOAL FIRST GAMES MODEL HEAD TENMODEL [short] : plays games with the kinder ending and keeps, for one board in five, what was said and how it ended. OUT.npy"""
import numpy as np,subprocess,sys,os
sys.path.insert(0,'/home/user/work/turbostack/training/tools');from ending_head import T,policy
o,g,first,n,model,head,tenmodel=sys.argv[1:8];g=int(g);two=g==10
if os.path.exists(o+'.npy'):sys.exit()
short=len(sys.argv)>8;env={**os.environ,**({'STOP':'1'} if short else {}),'PRUNED':'1',**({'TENPLAYER':tenmodel} if two else {}),'HIDDEN':o+'.h','TEN_TABLE':'/home/user/work/w/ten/table10.bin'}
with open(o+'.tmp','w') as f:subprocess.run(['/home/user/work/w/goals/two/goals-1','play',first,n,'0',str(g),model],env=env,stdout=f,check=True)
z=np.fromfile(o+'.h',T);W=np.fromfile(head,'<f4').reshape(21,10,65);net=np.fromfile(model,'<f4')[-650:].reshape(65,10);H=np.concatenate([z['h'],np.ones((len(z),1),'f4')],1);k=policy(z,two);sq=lambda x:1/(1+np.exp(-np.clip(x,-30,30)))
own=sq(H@net);E=np.zeros((len(z),10),'f4')
for j in range(21):
    s=k==j;E[s]=sq(H[s]@W[j].T)
for m in range(10):own[z['open']<=m,m]=0;E[z['open']<=m,m]=0
D=np.dtype([('game','<u4'),('left','u1'),('made','u1'),('goal','u1'),('over','u1'),('final','u1'),('own','<f4'),('says','<f4',10)]);r=np.zeros(len(z),D)
for c in('game','left','made','goal','over','final'):r[c]=z[c]
at=np.clip(g-z['made'].astype(int)-1,0,9);r['own']=own[np.arange(len(z)),at];made=z['made'].astype(int)
if two:t=np.fromfile(tenmodel,'<f4')[-130:-65];q=k>10;r['own'][q]=np.exp(np.clip(H[q]@t,-8,10)-10)
for f in range(1,11):r['says'][:,f-1]=np.where(made>=f,1,E[np.arange(len(z)),np.clip(f-made-1,0,9)])
r=r[(r['over']==0)&(r['made']<g)|((r['game']%5==0)&(not short))] # settled boards only from a fifth of the games
r=r if not short else r[(r['made']<g)];np.save(o+'.npy',r);os.remove(o+'.h');os.rename(o+'.tmp',o+'.csv')
