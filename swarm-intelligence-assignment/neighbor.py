import experiment as e
import json, csv
from collections import Counter
from pathlib import Path

def release(c, moves_allowed=True):
    classes = [[i for i,x in enumerate(c) if x==k] for k in range(max(c)+1)]
    for k in sorted(range(len(classes)),key=lambda k:len(classes[k]))[:4]:
        a=c[:]
        steps=[]
        palette = [x for x in range(len(classes)) if x!=k]
        for v in sorted(classes[k],key=lambda v:-e.DEGREE[v]):
            busy = Counter(a[w] for w in e.GRAPH[v])
            dest=next((x for x in palette if not busy[x]),None)
            if dest is None and moves_allowed:
                for x in palette:
                    if busy[x]!=1:
                        continue
                    w=next(u for u in e.GRAPH[v] if a[u]==x)
                    banned = {a[u] for u in e.GRAPH[w]} | {x,k}
                    new=next((y for y in palette if y not in banned),None)
                    if new is not None:
                        steps.append([w+1,x+1,new+1])
                        a[w]=new
                        dest=x
                        break
            if dest is None:
                break
            steps.append([v+1,k+1,dest+1])
            a[v]=dest
        else:
            assert len(set(a))==len(classes)-1 and all(a[i]!=a[j] for i,j in e.EDGES)
            return a,steps
    return c,[]

from time import perf_counter
from statistics import mean

def extended(c):
    if len(set(c))==20:
        return c
    a,steps=release(c)
    if not steps:
        return c
    labels={x:i for i,x in enumerate(dict.fromkeys(a))}
    return [labels[x] for x in a]

def main():
    orig=e.color_graph
    direct=e.remove_one_color
    def skip(c):
        return c if len(set(c))==20 else direct(c)
    with open('pairs.csv','w',newline='') as f, open('series.csv','w',newline='') as g:
        pair=csv.writer(f)
        series=csv.writer(g)
        pair.writerow(['method','seed','index','K','direct','neighbor'])
        series.writerow(['method','seed','operator','optimal','average','ms','first_opt','removed'])
        for method,param in [(0,3),(2,.65)]:
            name=e.NAMES[method]
            total=Counter()
            example=None
            times=[[] for _ in range(3)]
            opts=[[] for _ in range(3)]
            for seed in range(23,33):
                pool=[]
                def capture(*args,**kwargs):
                    c=orig(*args,**kwargs)
                    pool.append(c)
                    return c
                e.color_graph=capture
                ev=[]
                e.simulate(method,12,param,seed,20,ev)
                e.color_graph=orig
                assert len(pool)==144
                for i,c in enumerate(pool,1):
                    k=len(set(c))
                    assert k==ev[i-1][1] and all(c[u]!=c[v] for u,v in e.EDGES)
                    if k==20:
                        continue
                    old=direct(c)
                    a,steps=release(c)
                    simple=len(set(old))<k
                    assert simple==bool(release(c,False)[1])
                    pair.writerow([name,seed,i,k,int(simple),int(bool(steps))])
                    total[k,'n']+=1
                    total[k,'old']+=simple
                    total[k,'new']+=bool(steps)
                    total[k,'both']+=bool(steps) and simple
                    if k==21 and not simple and len(steps)==2 and steps[-1][1]==21 and not example:
                        example=dict(method=name,seed=seed,index=i,steps=steps,colors=[x+1 for x in c])
                        Path(f'example{method}.json').write_text(json.dumps(example))
                for offset in range(3):
                    idx=(seed-23+offset)%3
                    e.remove_one_color=[lambda c:c,skip,extended][idx]
                    ev=[]
                    start=perf_counter()
                    best,hit,history,count=e.simulate(method+int(idx>0),12,param,seed,20,ev)
                    ms=(perf_counter()-start)*1000
                    assert len(set(best))==20 and all(best[u]!=best[v] for u,v in e.EDGES)
                    times[idx].append(ms)
                    opts[idx].append(sum(k==20 for _,k,_ in ev))
                    series.writerow([name,seed,['base','direct','neighbor'][idx],opts[idx][-1],mean(k for _,k,_ in ev),ms,hit,count])
                e.remove_one_color=direct
            print(name,total,flush=True)
            print([sum(x) for x in opts],[round(mean(x),2) for x in times],opts,flush=True)
if __name__=='__main__':
    assert len(e.lower_bound())==20
    main()

