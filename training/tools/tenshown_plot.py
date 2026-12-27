"""python3 tools/tenshown_plot.py OUT.png   the app's shown chance of a perfect ten against what happened, before and after (results/tens/app-new/shown), and what each choice of networks gives up (apart-larger-rows.csv). Bars are one standard error, by game or board."""
import csv,sys,matplotlib;matplotlib.use('Agg');import matplotlib.pyplot as plt
plt.rcParams.update({'font.size':10,'text.color':'#191919','axes.labelcolor':'#666666','xtick.color':'#444444','ytick.color':'#444444','axes.edgecolor':'#cccccc'})
D='results/tens/app-new/';R=[r for r in csv.DictReader(open(D+'shown/shown.csv')) if r['games']=='strong'];P=[dict(boards=r[0],claims=r[1],lost_percent=r[3],se=r[4]) for r in csv.reader(open(D+'apart-larger-rows.csv'))];O,N='#257de0','#f47230';F=lambda r,k:float(r[k])
f,(a,b)=plt.subplots(1,2,figsize=(12,4.6),dpi=200,gridspec_kw=dict(width_ratios=[1.15,1]));x=range(len(R))
a.plot(x,[100*(F(r,'shown_before_percent')/F(r,'happened_percent')-1) for r in R],color=O,lw=2,marker='o',ms=6,label="The app's pair, its curves");a.errorbar(x,[100*(F(r,'shown_percent')/F(r,'happened_percent')-1) for r in R],[100*F(r,'se')/F(r,'happened_percent') for r in R],color=N,lw=2,marker='o',ms=6,elinewidth=1,label='The new pair, new curves')
a.axhline(0,color='#999999',lw=1);a.set_xticks(x,[r['pieces_from']+'–'+r['pieces_to'] for r in R]);a.set(xlabel='Pieces to come',ylim=(-25,5));a.set_title("Chance shown, % over or under what happened\n(40,000 games by the best player)",fontsize=10.5);a.legend(frameon=False,loc='lower right')
K=('strong','overhang','untidy','wrecked');w=.36
for i,(n,c,l) in enumerate((('pair',O,"The app's pair"),('ak',N,'The new pair'))):
    q=[next(r for r in P if r['boards']==k and r['claims']==n) for k in K];y=[F(r,'lost_percent') for r in q];b.bar([j+(i-.5)*(w+.03) for j in range(4)],y,w,color=c,label=l);b.errorbar([j+(i-.5)*(w+.03) for j in range(4)],y,[F(r,'se') for r in q],fmt='none',ecolor='#444444',elinewidth=1)
    for j,v in enumerate(y):b.text(j+(i-.5)*(w+.03),v+F(q[j],'se')+.07,'%.1f'%v,ha='center',fontsize=9)
b.set_xticks(range(4),['Strong play','Roof-like','Untidy','Wrecked']);b.set_title("Chance given up by the networks' favourite landing, %\n(about 1,000 boards a kind)",fontsize=10.5);b.legend(frameon=False)
for z in(a,b):z.spines[['top','right']].set_visible(False);z.grid(axis='y',color='#eeeeee');z.set_axisbelow(True);z.tick_params(length=0)
f.tight_layout();f.savefig(sys.argv[1])
