import csv
from itertools import combinations
from statistics import mean, median
from random import Random
from time import perf_counter
import experiment as e

def reduce_color(c, bound, move_neighbor):
    K = max(c)+1
    if K <= bound:
        return c
    classes = [[] for _ in range(K)]
    for v,k in enumerate(c):
        classes[k].append(v)
    for target in sorted(range(K),key=lambda k:len(classes[k]))[:4]:
        a = c.copy()
        for v in sorted(classes[target],key=lambda v:-e.DEGREE[v]):
            busy = {a[u] for u in e.GRAPH[v]}
            busy.add(target)
            dest = next((k for k in range(K) if k not in busy), None)
            if dest is None and move_neighbor:
                only = [None]*K
                for u in e.GRAPH[v]:
                    k = a[u]
                    only[k] = u if only[k] is None else -1
                for k,u in enumerate(only):
                    if k == target or u is None or u < 0:
                        continue
                    blocked = {a[j] for j in e.GRAPH[u]} | {target,k}
                    y = next((j for j in range(K) if j not in blocked), None)
                    if y is not None:
                        a[u] = y
                        dest = k
                        break
            if dest is None:
                break
            a[v] = dest
        else:
            label = {k:i for i,k in enumerate(dict.fromkeys(a))}
            return [label[k] for k in a]
    return c

def main():
    clique=e.lower_bound()
    assert all(a in e.GRAPH[b] for a,b in combinations(clique,2))
    bound=len(clique)
    ops={'base':None, 'direct':lambda c:reduce_color(c,bound,False),
         'neighbor':lambda c:reduce_color(c,bound,True), 'independent':None}
    cases=[(m,o) for m in (0,2) for o in ops]
    order=Random(2311)
    results={case:[] for case in cases}
    with open('validation.csv','w',newline='') as f,open('dynamics.csv','w',newline='') as g:
        writer=csv.writer(f)
        writer.writerow(['method','operator','seed','optimal','Kmean','first','ms','removed'])
        curves=csv.writer(g)
        curves.writerow(['method','operator','seed','eval','K','gbest'])
        for seed in range(1001,1031):
            order.shuffle(cases)
            initial={}
            for m,o in cases:
                record,ev=[],[]
                start=perf_counter()
                champion,hit,hist,moves=e.simulate(m,12,3 if m==0 else .65,seed,bound,ev,ops[o],o=='independent',record)
                ms=(perf_counter()-start)*1000
                assert len(ev)==len(record)==144
                for a,(_,score,_) in zip(record,ev):
                    assert len(a)==e.N and set(a)==set(range(score))
                    assert all(a[u]!=a[v] for u,v in e.EDGES)
                assert hit==next((i for i,k,_ in ev if k==bound),0)
                initial[m,o]=record[:12]
                optimal=sum(k==bound for _,k,_ in ev)
                results[m,o].append((optimal,ms,hit))
                writer.writerow([e.NAMES[m],o,seed,optimal,mean(k for _,k,_ in ev),hit,ms,moves])
                curves.writerows((e.NAMES[m],o,seed,*row) for row in ev)
            for m in (0,2):
                assert initial[m,'independent']==initial[m,'base']
            if seed%10==0: print('seed',seed,flush=True)
    for m in (0,2):
        for o in ops:
            n,ms,h=zip(*results[m,o])
            print(e.NAMES[m],o,sum(n),round(mean(n)/1.44,2),round(median(ms),2),round(mean(ms),2),max(h),sum(i==1 for i in h))
        for a,b in [('neighbor','direct'),('base','independent')]:
            diff=[x[0]-y[0] for x,y in zip(results[m,a],results[m,b])]
            print(a,b, sum(d>0 for d in diff),sum(d==0 for d in diff),sum(d<0 for d in diff),round(mean(diff)/1.44,2))
if __name__=='__main__':
    main()

