"""One deterministic baseline and an independent optimality certificate."""
import json
from itertools import combinations
from pathlib import Path

base = Path(__file__).resolve().parent
vertices = range(1, 129)
edges = {tuple(sorted(map(int, line.split()[1:])))
         for line in (base/'miles500.col').read_text().splitlines() if line.startswith('e ')}
adj = {v: set() for v in vertices}
for a, b in edges:
    adj[a].add(b)
    adj[b].add(a)

colors = {}
for v in sorted(vertices, key=lambda v: (-len(adj[v]), v)):
    used = {colors[w] for w in adj[v] if w in colors}
    colors[v] = next(c for c in range(len(vertices)) if c not in used)

clique = [int(x)+1 for x in (base/'graph_info.txt').read_text().splitlines()[1].split()]
assert len(set(clique)) == len(clique) == 20
assert all(b in adj[a] for a, b in combinations(clique, 2))
for i in range(4):
    sol = json.loads((base/f'best_{i}.json').read_text())
    vector = sol['colors']
    assert len(vector) == 128 and len(set(vector)) == sol['num_colors'] == len(clique)
    assert all(vector[a-1] != vector[b-1] for a, b in edges)
assert len(set(colors.values())) == 20 and all(colors[a]!=colors[b] for a,b in edges)
print(f'Greedy: {len(set(colors.values()))} colors. Verified {len(edges)} edges, 4 colorings, 190 clique pairs.')
