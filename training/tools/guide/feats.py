from lib import *
def feats(f,b0,idx,land): # visible numbers for each landing, about the board after it. columns 1-9 are the stack
    h=f.h;S=h[:,:9];d=np.diff(S,axis=1)       # step to the next column
    L=np.concatenate([np.full((len(h),1),99),S[:,:-1]],1);Rr=np.concatenate([S[:,1:],np.full((len(h),1),99)],1)
    # wall at right of column 9 is column 10: open, so no wall there
    Rr[:,8]=S[:,8]
    pit=np.minimum(L,Rr)-S;pit=np.maximum(pit,0);pit[:,8]=np.maximum(0,L[:,8]-S[:,8])*0
    o={}
    o['covered gaps']=f.gaps
    o['pits 3+ deep']=(pit>=3).sum(1);o['pits 2 deep']=(pit==2).sum(1);o['pits 1 deep']=(pit==1).sum(1)
    o['flat pairs']=(d==0).sum(1);o['step up 1']=(d==1).sum(1);o['step down 1']=(d==-1).sum(1)
    o['steps 2+ sum']=np.maximum(0,np.abs(d)-1).sum(1)
    o['no place for O']=((d==0).sum(1)==0)
    # S (flat) needs a,a,a+1 ; upright S needs step down 1 (left one higher by 1). Z mirrored
    o['no place for S']=~((d[:,:-1]==0)&(d[:,1:]==1)).any(1)&~(d==-1).any(1)
    o['no place for Z']=~((d[:,:-1]==-1)&(d[:,1:]==0)).any(1)&~(d==1).any(1)
    o['slope left high']=(S*(4-np.arange(9))).sum(1)/60. # height gained toward the left, per column
    o['left column high']=h[:,0]-h[:,1:4].mean(1)
    o['column 9 low']=np.maximum(0,h[:,7]-h[:,8])
    o['top height']=f.top
    o['column 10']=h[:,9]>b0.h[idx,9]
    o['ready rows']=np.minimum(f.run,4)
    o['burned 1']=land['lines']==1;o['burned 2']=land['lines']==2;o['burned 3']=land['lines']==3;o['trick']=land['lines']==4
    c=f.c;rowgap=np.zeros(len(h),int) # rows with a covered gap in them
    filled_above=np.cumsum(c,axis=1)>0;gap=~c&filled_above
    o['rows with gaps']=gap.any(2).sum(1)
    # filled cells sitting right on top of gaps in their column
    below=np.flip(np.cumsum(np.flip(gap,1),1),1);o['cells over gaps']=(c&(below>0)).sum((1,2))
    return {k:x.astype(float) for k,x in o.items()}
