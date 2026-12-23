from pathlib import Path
import csv
import json
from itertools import combinations
from random import Random
from statistics import median
from time import perf_counter
import experiment as e
from validation import reduce_color

def layers(graph):
    remaining=set(range(len(graph)))
    degree=list(map(len,graph))
    d=0
    while remaining:
        v=min(remaining,key=lambda i:(degree[i],i))
        d=max(d,degree[v])
        remaining.remove(v)
        for u in graph[v] & remaining:
            degree[u]-=1
    remaining=set(range(len(graph)))
    groups=[]
    while remaining:
        group=sorted(v for v in remaining if len(graph[v] & remaining)<=d)
        assert group
        groups.append(group)
        remaining.difference_update(group)
    return d,groups

def decoder(groups):
    def order(keys):
        return [v for group in reversed(groups)
                for v in sorted(group,key=lambda i:-(e.DEGREE[i]+.30*keys[i]))]
    return order

def verify(d,groups,clique):
    remaining=set(range(e.N))
    for group in groups:
        assert group==sorted(v for v in remaining if len(e.GRAPH[v]&remaining)<=d)
        remaining.difference_update(group)
    assert not remaining
    assert len(clique)==len(set(clique))==d+1
    assert all(u in e.GRAPH[v] for u,v in combinations(clique,2))

def canonical(c):
    labels={k:i for i,k in enumerate(dict.fromkeys(c))}
    return tuple(labels[k] for k in c)

def main():
    d,groups=layers(e.GRAPH)
    clique=e.lower_bound()
    verify(d,groups,clique)
    bound=len(clique)
    print('d =',d,'sizes:',list(map(len,groups)),flush=True)
    proof={'d':d,'layers':[[v+1 for v in a] for a in groups],
           'clique':sorted(v+1 for v in clique)}
    first=e.color_graph([0]*e.N,None,order=decoder(groups))
    assert len(set(first))==bound and all(first[i]!=first[j] for i,j in e.EDGES)
    proof['greedy_colors']=[k+1 for k in first]
    Path('layers.json').write_text(json.dumps(proof,indent=2))
    move=lambda c:reduce_color(c,bound,True)
    rows=[]
    jobs=[(m,op) for m in (0,2) for op in ('neighbor','layers')]
    random_order=Random(2311)
    with open('layers.csv','w',newline='') as f:
        writer=csv.writer(f)
        writer.writerow(['method','operator','seed','optimal','first','ms','unique'])
        for seed in range(1001,1031):
            random_order.shuffle(jobs)
            for m,op in jobs:
                ev,record=[],[]
                start=perf_counter()
                order=decoder(layers(e.GRAPH)[1]) if op=='layers' else None
                best,hit,_,_=e.simulate(m,12,3 if m==0 else .65,seed,bound,ev,
                     improve=move if op=='neighbor' else None,record=record,order=order)
                ms=1000*(perf_counter()-start)
                assert len(record)==len(ev)==144
                for c,(_,k,_) in zip(record,ev):
                    assert len(c)==e.N and len(set(c))==k
                    assert all(c[i]!=c[j] for i,j in e.EDGES)
                    if op=='layers':
                        assert k==bound
                n=sum(k==bound for _,k,_ in ev)
                unique=len(set(map(canonical,record)))
                row=[e.NAMES[m],op,seed,n,hit,ms,unique]
                rows.append(row)
                writer.writerow(row)
            if not seed%10: print(seed,flush=True)
    for m,op in sorted(jobs):
        group=[r for r in rows if r[:2]==[e.NAMES[m],op]]
        print(e.NAMES[m],op,sum(r[3] for r in group), 'first',sum(r[4]==1 for r in group),
              'ms',median(r[5] for r in group),'unique',min(r[6] for r in group),median(r[6] for r in group))
if __name__=='__main__':
    main()
