from collections import defaultdict
from pathlib import Path
from statistics import mean, stdev
import csv, json

def rows(name):
    with open(name, newline='') as f:
        return list(csv.DictReader(f))

groups = defaultdict(list)
for r in rows('runs.csv'):
    groups[(int(r['method']),int(r['size']),float(r['param']))].append(r)
assert len(groups) == 20 and all(len(g)==10 for g in groups.values())
trace = defaultdict(list)
for r in rows('trace.csv'):
    trace[(int(r['method']),int(r['size']),float(r['param']),int(r['iteration']))].append(r)
for key, group in groups.items():
    for r in group:
        series = [next(item for item in trace[(*key,t)] if item['seed']==r['seed']) for t in range(1,144//key[1]+1)]
        best = [int(item['best']) for item in series]
        assert best == sorted(best,reverse=True) and best[-1]==int(r['colors'])

# Check each evaluation against the run result and the iteration checkpoints.
evaluation_groups = defaultdict(list)
for row in rows('evaluations.csv'):
    run_key = (int(row['method']), int(row['size']), float(row['param']), int(row['seed']))
    evaluation_groups[run_key].append(row)
assert len(evaluation_groups) == sum(map(len, groups.values()))
for key, group in groups.items():
    for run in group:
        seed = int(run['seed'])
        evaluations = evaluation_groups[(*key, seed)]
        assert len(evaluations) == 144
        best_so_far = int(evaluations[0]['candidate'])
        first_opt = 0
        for index, evaluation in enumerate(evaluations, start=1):
            assert int(evaluation['eval']) == index
            best_so_far = min(best_so_far, int(evaluation['candidate']))
            assert int(evaluation['best']) == best_so_far
            if best_so_far == 20 and not first_opt:
                first_opt = index
            if index % key[1] == 0:
                checkpoint = next(item for item in trace[(*key, index // key[1])] if int(item['seed']) == seed)
                assert int(checkpoint['best']) == best_so_far
        assert best_so_far == int(run['colors']) and first_opt == int(run['first_opt'])

meta = Path('graph_info.txt').read_text().splitlines()
n,m,degree,lower = map(int,meta[0].split())
clique = list(map(int,meta[1].split()))
lines = Path('solutions.txt').read_text().splitlines()
sols = [list(map(int,lines[i].split())) for i in range(1,8,2)]
assert all(len(s)==n for s in sols)
edges = set()
with open('graph.txt') as graph:
    assert int(next(graph)) == n
    for line in graph:
        a,b = map(int,line.split())
        assert all(s[a] != s[b] for s in sols)
        edges.add((a,b))
assert len(edges)==m
assert len(set(clique))==lower and all((max(a,b),min(a,b)) in edges for i,a in enumerate(clique) for b in clique[:i])
for i,s in enumerate(sols):
    assert len(set(s)) == min(int(r['colors']) for key,g in groups.items() if key[0]==i for r in g)
    Path(f'best_{i}.json').write_text(json.dumps(dict(instance='miles500.col',num_colors=len(set(s)),colors=s)))

def stats(key):
    g=groups[key]
    x=[int(r['colors']) for r in g]
    return dict(values=x,best=min(x),worst=max(x),mean=mean(x),sd=stdev(x),seconds=mean(float(r['seconds']) for r in g))

configs=[]
curves=[]
for i in range(4):
    p=3 if i<2 else .65
    keys=[(i,12,p),(i,6,p),(i,24,p),(i,12,1 if i<2 else .35),(i,12,5 if i<2 else .9)]
    configs.append([stats(k) for k in keys])
    curves.append([dict(best=mean(float(r['best']) for r in trace[(i,12,p,t)]),
                        mean=mean(float(r['mean']) for r in trace[(i,12,p,t)]),
                        sd=mean(float(r['sd']) for r in trace[(i,12,p,t)])) for t in range(1,13)])
data=dict(n=n,m=m,max_degree=degree,lower=lower,configs=configs,curves=curves,champions=[len(set(s)) for s in sols])
Path('stats.json').write_text(json.dumps(data))
print(json.dumps({k:v for k,v in data.items() if k!='curves'},indent=2))

