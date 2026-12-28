"""Reading src/tenproof.c's verdicts (PLAN.md, "Proving that a board can't make ten").
  python3 tools/tenproof.py boards KIND=PREFIX,PREFIX...        by kind of start and Tetrises to make: boards with a hole, share proven lost by the old proof and by the new one, errors by game
  python3 tools/tenproof.py fooled NAME=DIR ...                 the landings tools/tenfooled.sh played on (DIR/proof.csv: `tenproof read` on DIR/boards.txt): of those each pair calls likely, how many came out hopeless, how many never won, how many are proven lost
  python3 tools/tenproof.py exact FILE                          `tenproof read` with exact counts: of boards no pieces can win, how many are proven lost"""
import sys,csv,glob,numpy as np
what=sys.argv[1]
if what=='boards':
    print('start,to_make,boards,with_a_hole,old_percent,old_se,new_percent,new_se,gave_up,open_lost,winnable_with_hole,winnable_called_lost')
    for a in sys.argv[2:]:
        k,P=a.split('=');P=[p for p in P.split(',')];L=np.concatenate([np.fromfile(p+'.lost','<f4').reshape(-1,6) for p in P]);C=np.concatenate([np.fromfile(p+'.claims','<f4').reshape(-1,3) for p in P]);G=np.concatenate([np.fromfile(p+'.more','<f4').reshape(-1,2)[:,1]+1e6*i for i,p in enumerate(P)]);assert len(L)==len(C)==len(G)
        for m in [*range(1,11),'all']:
            s=np.ones(len(L),bool) if m=='all' else L[:,1]==m;h=s&(L[:,2]>0)
            if not s.sum():continue
            r=[]
            for c in(3,4):
                x=(L[h,c]==1).astype(float);p=x.mean() if len(x) else 0;g=np.unique(G[h],return_inverse=True)[1] if len(x) else np.zeros(0,int);r+=['%.2f'%(100*p),'%.2f'%(100*(np.bincount(g,x-p)**2).sum()**.5/max(1,len(x)))]
            w=C[:,2]>0;print(k,m,s.sum(),h.sum(),*r,(L[h,4]==2).sum(),(L[s&(L[:,2]==0),4]==1).sum(),(h&w).sum(),(s&w&(L[:,4]==1)).sum(),sep=',')
if what=='fooled':
    print('test,pair,called_likely,hopeless,hopeless_proven_old,hopeless_proven_new,hopeless_with_hole,never_won,never_won_proven_new,proven_new_but_not_hopeless,left_after_proof')
    for a in sys.argv[2:]:
        k,O=a.split('=');F=list(csv.DictReader(open(O+'/flagged.csv')));V=[l.strip().split(',') for l in open(O+'/proof.csv')];assert len(V)==len(F);old=np.array([v[3]=='1' for v in V]);new=np.array([v[9]=='1' for v in V]);hole=np.array([int(v[2])>0 for v in V]);S=[];W=np.zeros(len(F))
        for x in 'EC': # as tools/tenfooled.py reads them
            G=np.array([(int(r['game'])//1000,1225*float(r['chance']),1225*float(r['luck'])) for f in glob.glob(f'{O}/play-{x}-*.csv') for r in csv.DictReader(open(f))]);i=G[:,0].astype(int);assert len(np.unique(i))==len(F);n=np.bincount(i);c,l=(np.bincount(i,G[:,q])/n for q in(1,2));dc,dl=G[:,1]-c[i],G[:,2]-l[i];S.append(c-(dc*dl).sum()/(dl**2).sum()*l);W+=np.bincount(i,G[:,1]>0)
        made=np.maximum(0,np.mean(S,0))/100;assert not (new&(W>0)).any(),'a proven lost board was won'
        for q,p in enumerate(('today','other')):
            f=np.array([int(r[f'{"ab"[q]}_flags'])>0 for r in F]);b=f&(made<=np.array([float(r[f'{"ab"[q]}_shows']) for r in F])/10);print(k,p,f.sum(),b.sum(),(b&old).sum(),(b&new).sum(),(b&hole).sum(),(f&(W==0)).sum(),(f&(W==0)&new).sum(),(f&new&~b).sum(),(b&~new).sum(),sep=',')
if what=='exact':
    V=np.array([[float(x) for x in l.split(',')] for l in open(sys.argv[2])]);V=V[V[:,-1]>=0]
    print('to_make,hole,boards,none_can_win,proven_old,proven_new,winnable_called_lost')
    for m in(1,2,3):
        for h in(0,1):
            s=(V[:,1]==m)&((V[:,2]>0)==h);z=s&(V[:,-1]==0)
            if s.any():print(m,h,s.sum(),z.sum(),(z&(V[:,3]==1)).sum(),(z&(V[:,9]==1)).sum(),(s&(V[:,-1]>0)&(V[:,9]==1)).sum(),sep=',')
