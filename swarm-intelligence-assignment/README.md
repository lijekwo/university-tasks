# Swarm Intelligence Assignment

**Task 11 · Variant 23 · Graph coloring in Python**

How many colors does it take to color the 128 vertices of `miles500.col` so that adjacent vertices have different colors? The answer is **20**. All four algorithms found a valid 20-color solution. A clique of 20 mutually adjacent vertices proves that fewer colors are impossible.

## Run the experiment

The scripts use the Python standard library. From the repository root, run these commands in order:

```sh
cd swarm-intelligence-assignment
python experiment.py
python stats_miles.py
python control.py
```

The final command checks each saved coloring against all 1,170 edges and verifies all 190 pairs in the clique. Its expected output is:

```text
Greedy: 20 colors. Verified 1170 edges, 4 colorings, 190 clique pairs.
```

## Methods

- **Ant Colony Optimization (ACO).** Each ant builds a coloring one vertex at a time. Pheromone weights influence the choice among available colors. After each iteration, all ants reinforce the assignments in their solutions.
- **Particle Swarm Optimization (PSO).** Each particle stores numerical keys that influence vertex order. A greedy decoder visits the vertices in that order and assigns the first available color.
- **Local search.** Both methods also have a version that tries to remove one small color class by moving its vertices to other classes. An unsuccessful attempt is rolled back.

## Results

Each method was tested with five configurations and five random seeds (23–27), for 100 runs in total. Each run evaluated 144 candidate colorings. The main configuration used 12 agents for 12 iterations.

| Method | Runs reaching 20 colors | Candidates improved by local search |
| --- | ---: | ---: |
| ACO | 25/25 | — |
| ACO + local search | 25/25 | 61/3,600 |
| PSO | 25/25 | — |
| PSO + local search | 25/25 | 2/3,600 |

A single greedy pass in decreasing vertex degree also reached 20 colors. In the main configuration, local search improved individual candidates while leaving the evaluation of the first optimum unchanged for every paired seed.

## Files

| File | Purpose |
| --- | --- |
| [experiment.py](experiment.py) | Reads the graph, runs the four algorithms and records per-run and per-iteration results. |
| [stats_miles.py](stats_miles.py) | Checks the run histories and writes summary statistics and the four best colorings. |
| [control.py](control.py) | Runs the deterministic greedy baseline and independently verifies the optimality certificate using the original graph. |
| [miles500.col](miles500.col) | Stanford GraphBase benchmark in DIMACS format. Each undirected edge appears in both directions. |

After running the scripts, open `runs.csv` for final color counts, first-optimum evaluations and timings, or `trace.csv` for progress by iteration. Method IDs 0–3 follow the order in the results table. Timings depend on the machine.

Benchmark sources: [DIMACS graph file](https://mat.tepper.cmu.edu/COLOR/instances/miles500.col) · [graph coloring catalog](https://mat.tepper.cmu.edu/COLOR/instances.html).
