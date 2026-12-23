"""ACO and PSO for the miles500 DIMACS graph (Python standard library)."""
import csv
from math import sqrt
from pathlib import Path
from random import Random
from time import perf_counter

SOURCE = Path(__file__).resolve().parent
NAMES = ['ACO', 'ACO + local', 'PSO', 'PSO + local']

def read_graph():
    lines = (SOURCE / 'miles500.col').read_text().splitlines()
    n, records = map(int, next(line for line in lines if line.startswith('p ')).split()[2:])
    pairs = [tuple(map(int, line.split()[1:])) for line in lines if line.startswith('e ')]
    assert len(pairs) == records and len(set(pairs)) == records
    assert set(pairs) == {(v,u) for u,v in pairs}
    neighbors = [set() for _ in range(n)]
    for u,v in pairs:
        assert 1 <= u <= n and 1 <= v <= n and u != v
        neighbors[u-1].add(v-1)
    return neighbors

GRAPH = read_graph()
N = len(GRAPH)
EDGES = [(i,j) for i in range(N) for j in sorted(GRAPH[i]) if i>j]
MAX_DEGREE = max(map(len,GRAPH))
DEGREE = [len(adj)/MAX_DEGREE for adj in GRAPH]

def vertex_order(keys):
    return sorted(range(N), key=lambda i: -(DEGREE[i]+0.30*keys[i]))

def color_graph(keys, rng, pheromone=None, heuristic=None, order=None):
    colors = [-1]*N
    used = 0
    for i in (order or vertex_order)(keys):
        forbidden = {colors[j] for j in GRAPH[i]}
        allowed = [k for k in range(used) if k not in forbidden]
        if not allowed:
            colors[i] = used
            used += 1
        elif pheromone is None:
            colors[i] = allowed[0]
        else:
            weights = [pheromone[i][k]*heuristic[k] for k in allowed]
            colors[i] = rng.choices(allowed, weights=weights)[0]
    return colors

def remove_one_color(colors):
    classes = [[] for _ in range(max(colors)+1)]
    for i,k in enumerate(colors):
        classes[k].append(i)
    for target in sorted(range(len(classes)), key=lambda k: len(classes[k]))[:4]:
        candidate = colors.copy()
        for i in sorted(classes[target], key=lambda v: -DEGREE[v]):
            forbidden = {candidate[j] for j in GRAPH[i]} | {target}
            available = next((k for k in range(len(classes)) if k not in forbidden), None)
            if available is None:
                break
            candidate[i] = available
        else:
            labels = {k:i for i,k in enumerate(dict.fromkeys(candidate))}
            return [labels[k] for k in candidate]
    return colors

def fitness(colors):
    sizes = [0]*(max(colors)+1)
    for k in colors:
        sizes[k] += 1
    return len(sizes), -sum(s*s for s in sizes)

def lower_bound():
    rng = Random(3499)
    best = []
    for _ in range(300):
        clique = []
        for i in vertex_order([5*rng.random() for _ in range(N)]):
            if all(j in GRAPH[i] for j in clique):
                clique.append(i)
        if len(clique)>len(best):
            best = clique
    return best

def clamp(x,lo,hi):
    return max(lo,min(hi,x))

def simulate(method,size,param,seed,bound, evaluations, improve=None, independent=False, record=None, order=None):
    rng = Random(seed)
    ant,local = method<2, bool(method%2)
    global_score = (N+1,0)
    champion = None
    first_opt = 0
    removed = 0
    history = []
    if ant:
        tau = [[1.0]*N for _ in range(N)]
        eta = [(1+k/12)**(-param) for k in range(N)]
    else:
        positions = [[rng.random() for _ in range(N)] for _ in range(size)]
        velocities = [[rng.uniform(-.1,.1) for _ in range(N)] for _ in range(size)]
        personal_scores = [(N+1,0)]*size
        personal_keys = [None]*size
    for t in range(1,144//size+1):
        scores = []
        deposits = []
        for a in range(size):
            keys = [rng.random() for _ in range(N)] if ant else positions[a]
            colors = color_graph(keys,rng,tau,eta,order) if ant else color_graph(keys,rng,order=order)
            if local or improve is not None:
                improved = (improve or remove_one_color)(colors)
                removed += int(improved is not colors)
                colors = improved
            if record is not None:
                record.append(colors)
            score = fitness(colors)
            scores.append(score[0])
            if score[0]==bound and not first_opt:
                first_opt = (t-1)*size+a+1
            if ant:
                deposits.append((colors, 50/score[0]))
            if score<global_score:
                global_score,champion,global_keys = score,colors,keys.copy()
            evaluations.append(((t-1)*size+a+1, score[0], global_score[0]))
            if not ant and score<personal_scores[a]:
                personal_scores[a],personal_keys[a] = score,keys.copy()
        if independent:
            if not ant:
                positions = [[rng.random() for _ in range(N)] for _ in range(size)]
        elif ant:
            for i,row in enumerate(tau):
                tau[i] = [.8*x for x in row]
            for colors, amount in deposits:
                for i,k in enumerate(colors):
                    tau[i][k] += amount
        else:
            for a in range(size):
                for i,x in enumerate(positions[a]):
                    v = param*velocities[a][i]+1.4*rng.random()*(personal_keys[a][i]-x)+1.4*rng.random()*(global_keys[i]-x)
                    velocities[a][i] = clamp(v,-.35,.35)
                    positions[a][i] = clamp(x+velocities[a][i],0,1)
        average = sum(scores)/size
        sd = sqrt(sum((x-average)**2 for x in scores)/size)
        history.append([method,size,param,seed,t,t*size,global_score[0],average,sd])
    return champion,first_opt,history,removed

def main():
    clique = lower_bound()
    assert len(clique)==20
    # A single directed listing per undirected edge is enough for validation.
    Path('graph.txt').write_text(str(N)+'\n'+''.join(f'{u} {v}\n' for u,v in EDGES))
    Path('graph_info.txt').write_text(f'{N} {len(EDGES)} {MAX_DEGREE} {len(clique)}\n'+' '.join(map(str,clique))+'\n')
    with open('evaluations.csv','w',newline='') as events, open('runs.csv','w',newline='') as runs, open('trace.csv','w',newline='') as trace, open('solutions.txt','w') as solutions:
        writer = csv.writer(events)
        writer.writerow(['method','size','param','seed','eval','candidate','best'])
        r,t = csv.writer(runs),csv.writer(trace)
        r.writerow(['method','size','param','seed','colors','seconds','first_opt','removed'])
        t.writerow(['method','size','param','seed','iteration','evals','best','mean','sd'])
        for method in range(4):
            ant = method<2
            default = 3 if ant else .65
            settings = [(12,default),(6,default),(24,default),(12,1 if ant else .35),(12,5 if ant else .90)]
            champion = None
            for size,param in settings:
                for seed in range(23,33):
                    evaluations = []
                    started = perf_counter()
                    colors,hit,history,removed = simulate(method,size,param,seed,len(clique),evaluations)
                    seconds = perf_counter()-started
                    assert all(colors[u]!=colors[v] for u,v in EDGES)
                    r.writerow([method,size,param,seed,fitness(colors)[0],seconds,hit,removed])
                    t.writerows(history)
                    writer.writerows((method,size,param,seed,*row) for row in evaluations)
                    if champion is None or fitness(colors)<fitness(champion):
                        champion = colors
            solutions.write(f'{method} {fitness(champion)[0]}\n'+' '.join(map(str,champion))+'\n')
            print(NAMES[method], fitness(champion)[0],flush=True)

if __name__ == '__main__':
    main()

