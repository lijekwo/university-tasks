import sys
import csv
from pathlib import Path
import subprocess
import json
from itertools import combinations

here=Path(__file__).resolve().parent
ref=here/'reference'

def read(path):
    with path.open(encoding='utf-8',newline='') as f:
        return list(csv.DictReader(f))

def check():
    edges={tuple(sorted(map(int,line.split()[1:]))) for line in (here/'miles500.col').read_text().splitlines() if line.startswith('e ')}
    cert=json.loads((ref/'certificate.json').read_text())
    clique=sorted(cert['clique'])
    assert len(edges)==1170 and len(set(clique))==20
    assert all(pair in edges for pair in combinations(clique,2))
    for c in cert['colorings'].values():
        assert len(c)==128 and len(set(c))==20
        assert all(c[u-1]!=c[v-1] for u,v in edges)
    for filename,n in [('layers.csv',120),('runs.csv',200),('trace.csv',2640),('evaluations.csv',28800),('pairs.csv',898),('series.csv',60),('validation.csv',240),('dynamics.csv',34560)]:
        rows=read(ref/filename)
        assert len(rows)==n, (filename,len(rows))
        if (here/filename).exists():
            current=read(here/filename)
            for x,y in zip(current,rows,strict=True):
                for k,val in y.items():
                    if k in ('seconds','ms'):
                        continue
                    if k in ('mean','sd','Kmean','average','param'):
                        assert abs(float(x[k])-float(val))<1e-9
                    else:
                        assert val==x[k], (filename,x,y)
    proof=json.loads((ref/'layers.json').read_text())
    groups=proof['layers']
    active=set(range(1,129))
    nbr={v:set() for v in active}
    for a,b in edges:
        nbr[a].add(b)
        nbr[b].add(a)
    assert len(proof['clique'])==len(set(proof['clique']))==proof['d']+1
    assert all(tuple(sorted(pair)) in edges for pair in combinations(proof['clique'],2))
    for group in groups:
        assert sorted(group)==sorted(v for v in active if len(nbr[v]&active)<=proof['d'])
        active.difference_update(group)
    assert not active
    assert len(groups[-1])==19 and all(a in nbr[b] for a,b in combinations(groups[-1],2))
    assert 82 in groups[-2] and len(nbr[82])==26 and set(groups[-1])<=nbr[82] and 123 not in nbr[82]
    assert len(set(proof['greedy_colors']))==20 and all(proof['greedy_colors'][u-1]!=proof['greedy_colors'][v-1] for u,v in edges)
    new=read(ref/'layers.csv')
    baseline=read(ref/'validation.csv')
    for m in ['ACO','PSO']:
        rows=[r for r in new if r['method']==m and r['operator']=='layers']
        assert len(rows)==30 and all(r['optimal']=='144' and r['first']=='1' for r in rows)
        for k in ['optimal','first']:
            test={r['seed']:r[k] for r in new if r['method']==m and r['operator']=='neighbor'}
            original={r['seed']:r[k] for r in baseline if r['method']==m and r['operator']=='neighbor'}
            assert test==original
    if (here/'layers.json').exists():
        assert json.loads((here/'layers.json').read_text())==proof
    for m in (0,2):
        d=json.loads((ref/f'example{m}.json').read_text())
        a=[0]+d['colors']
        assert len(set(a[1:]))==21 and all(a[u]!=a[v] for u,v in edges)
        for i,(v,old,new) in enumerate(d['steps']):
            assert a[v]==old
            a[v]=new
            assert all(a[u]!=a[v] for u,v in edges)
            assert len(set(a[1:]))==21-i
    print('Certificates and logs verified.')

if __name__=='__main__':
    if not __debug__:
        raise RuntimeError('Run without -O to keep data validation enabled.')
    if '--check' not in sys.argv:
        for script in ['experiment.py','stats_miles.py','control.py','neighbor.py','validation.py','summary.py','layers.py']:
            subprocess.run([sys.executable, str(here/script)],cwd=here,check=True)
    check()

