from pathlib import Path
from statistics import mean, median
from random import Random
from collections import defaultdict
import csv,json

def main():
    rows=list(csv.DictReader(open('validation.csv')))
    events=list(csv.DictReader(open('dynamics.csv')))
    assert len(rows)==240 and len(events)==34560
    by_run=defaultdict(list)
    for x in events:
        key=(x['method'],x['operator'],int(x['seed']))
        a=by_run[key]
        assert int(x['eval'])==len(a)+1
        a.append(int(x['K']))
        assert int(x['gbest'])==min(a)
    assert len(by_run)==240
    for r in rows:
        a=by_run[r['method'],r['operator'],int(r['seed'])]
        assert len(a)==144 and a.count(20)==int(r['optimal'])
        assert min(a)==20 and a.index(20)+1==int(r['first'])
    out={}
    for method in ('ACO','PSO'):
        data={}
        out[method]=result={}
        for op in ('base','direct','neighbor','independent'):
            batch=sorted([r for r in rows if r['method']==method and r['operator']==op],key=lambda r:int(r['seed']))
            assert [int(x['seed']) for x in batch]==list(range(1001,1031))
            counts=[int(x['optimal']) for x in batch]
            data[op]=counts
            first=[int(x['first']) for x in batch]
            curves=[by_run[method,op,seed] for seed in range(1001,1031)]
            result[op]=dict(total=sum(counts),pct=mean(counts)/1.44,ms=median(float(x['ms']) for x in batch),
              first_max=max(first),first_count=first.count(1),meanK=mean(float(x['Kmean']) for x in batch),
              curve=[sum(a[i:i+12].count(20) for a in curves)/3.6 for i in range(0,144,12)])
        for name,left,right in [('local','neighbor','direct'),('learning','base','independent')]:
            diffs=[x-y for x,y in zip(data[left],data[right])]
            rng=Random(2311)
            means=sorted(sum(rng.choices(diffs,k=30))/43.2 for _ in range(10000))
            result[name]=dict(delta=mean(diffs)/1.44,low=means[249],high=means[9749],
             wins=sum(x>0 for x in diffs),ties=diffs.count(0),losses=sum(x<0 for x in diffs),
             differences=diffs)
            print(method,name,result[name])
    Path('comparison.json').write_text(json.dumps(out,indent=2))

if __name__=='__main__':
    main()
