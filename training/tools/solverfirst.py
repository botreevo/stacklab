"""The hunt solver's odds for the first piece at each level, 0 to +20, by the app's own networks, and some deals of the solver on their chances.
    python3 tools/solverfirst.py app-luck/ten-mended     makes solver-first.csv and solver-examples.csv there (needs node)
The empty board, 100 pieces to come, today's table results/luck/budget/small/up.txt and the rule in tools/smalldeal.py. `left` is the budget after the piece: 98 x (.0425 x level)^2 less what the deal cost, in millionths, rounded down, and the cost up."""
import sys,json,subprocess,csv,math,os
sys.path.insert(0,os.path.dirname(__file__));import smalldeal as S
D=sys.argv[1];T=S.Table(os.path.join(os.path.dirname(__file__),'../results/luck/budget/small/up.txt'))
js='''const d=process.argv[1]+"/",fs=require("fs"),r=x=>fs.readFileSync(d+x);
const src=fs.readFileSync(d+"check.js","utf8").match(/ten-[a-z0-9-]+-16\\.weights/g);const t=require(d+"ten-luck.js")(r(src[0]),undefined,r(src[1]));
const at=JSON.parse(fs.readFileSync(d+"luck-boards.json"));console.log(JSON.stringify(at.map(b=>({board:b.board,left:b.left,tetrises:b.tetrises,kind:b.kind,chances:t.chances({board:b.board,left:b.left,tetrises:b.tetrises,rough:true})}))))'''
B=json.loads(subprocess.run(['node','-e',js,os.path.abspath(D)],capture_output=True,text=True,check=True).stdout)
q=lambda b:[min(1,12.25*c) for c in b['chances']]
e=next(b for b in B if b['left']==100 and not any(b['board']));P='IOJLSZT'
with open(D+'/solver-first.csv','w') as f:
    w=csv.writer(f,lineterminator='\n');w.writerow(['level']+['first_'+p for p in P]+['budget','left'])
    for l in range(21):
        full=math.floor(98*(.0425*l)**2*1e6+.001);x,m=S.deal(T,q(e),100,full/1e6,1);w.writerow([l]+[repr(v) for v in S.odds(x)]+[f'{full/1e6:.6f}',f'{(full-math.ceil(m*1e6-1e-6))/1e6:.6f}'])
pick=[b for b in B if b['left']>=9 and any(c>0 for c in b['chances']) and any(b['board'])];pick=pick[::max(1,len(pick)//12)][:12]
with open(D+'/solver-examples.csv','w') as f:
    w=csv.writer(f,lineterminator='\n');w.writerow(['rows','to_come','tetrises','level','budget_left']+['chance_'+p for p in P]+['x_'+p for p in P]+['odds_'+p for p in P]+['cost'])
    for b in pick:
        for l in(1,5,10,20):
            have=round((b['left']-2)*(.0425*l)**2,6);x,m=S.deal(T,q(b),b['left'],have,1);w.writerow([' '.join(map(str,b['board'])),b['left'],b['tetrises'],l,have]+[repr(c) for c in b['chances']]+[f'{v:.9f}' for v in x]+[f'{v:.9f}' for v in S.odds(x)]+[f'{m:.9f}'])
