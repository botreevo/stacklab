from rules import *
def cut(P,w,name,x,edges):
    for lo,hi in zip(edges[:-1],edges[1:]):
        m=(x>=lo)&(x<hi)
        if m.sum()>40:print(f'  {name:26s} {lo}..{hi-1:<3d}',f'{m.sum():5d}','all six',f'{100*w[:,m].all(0).mean():3.0f}','five+',f'{100*(w[:,m].sum(0)>=5).mean():3.0f}','none',f'{100*(~w[:,m]).all(0).mean():3.0f}')
for r,(P,w) in out.items():
    i,x,y=P.T;print(r,len(P))
    cut(P,w,'top',b0.top[i],[0,4,7,10,13,16]);cut(P,w,'ready',b0.run[i],[0,1,2,3,4,9]);cut(P,w,'gaps',b0.gaps[i],[0,1,2,4,9,99]);cut(P,w,'piece',a['piece'][i],list(range(8)));cut(P,w,'rough x-y',(rough[x]-rough[y]).astype(int),[-20,-8,-4,-2,0,1,2,3,5,9,30])
    cut(P,w,'lines x',ln[x],[0,1,2,3,4]);cut(P,w,'lines y',ln[y],[0,1,2,3,4]);cut(P,w,'col9 on x',(f.h[x,8]>b0.h[i,8]).astype(int),[0,1,2]);cut(P,w,'col10 height',b0.h[i,9],[0,1,2,4,16]);cut(P,w,'col9-col10',(b0.h[i,8]-b0.h[i,9]),[-15,-3,0,1,2,3,4,9]);cut(P,w,'gaps opened/thinned x',ng[x].astype(int),[-9,-1,0,1])
    h=f.h;cut(P,w,'slot at left wall y',((h[y,1]-h[y,0]>=3)&~(b0.h[i,1]-b0.h[i,0]>=3)).astype(int),[0,1,2])
    deep=np.minimum(np.concatenate([np.full((len(y),1),99),h[y,:7]],1),h[y,1:9])-h[y,:8];cut(P,w,'depth of slot y',deep.max(1),[0,3,4,5,6,15])
