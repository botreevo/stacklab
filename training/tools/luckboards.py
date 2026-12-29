"""Worked examples of the approved luck rule for an app folder: python3 tools/luckboards.py app-luck/NAME     from training/. Its boards.json and strengths.csv make luck-boards.json: the seven odds at +1, +5, +10 and +20 for every board, I O J L S Z T.
x = strength x ln(the piece's chance, never under a thousandth of the best one's), less the seven's average; odds go as e^x. Even if no piece has a chance. With four or more to come."""
import sys,json,csv,math
D=sys.argv[1];S={int(r['level']):float(r['strength']) for r in csv.DictReader(open(D+'/strengths.csv'))};out=[]
def odds(q,s):
    t=max(q)
    if t<=0:return [1/7]*7
    x=[s*math.log(max(v/t,.001)) for v in q];e=[math.exp(v-max(x)) for v in x];return [v/sum(e) for v in e]
for b in json.load(open(D+'/boards.json')):
    assert b['left']>3;out.append(dict(kind=b['kind'],board=b['board'],left=b['left'],tetrises=b['tetrises'],chances=b['chances'],odds={f'+{l}':[float(f'{v:.7g}') for v in odds(b['chances'],S[l])] for l in(1,5,10,20)}))
open(D+'/luck-boards.json','w').write('[\n'+',\n'.join(json.dumps(x,separators=(',',':')) for x in out)+'\n]\n');print(len(out),'boards')
