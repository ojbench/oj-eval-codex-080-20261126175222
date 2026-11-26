"""Compare against explicit simple-cycle enumeration and test large graphs."""
import itertools
import random
import subprocess


def run(n, edges):
    data = f"{n} {len(edges)}\n" + "".join(
        f"{u + 1} {v + 1}\n" for u, v in edges
    )
    return int(subprocess.check_output(["./code"], input=data.encode(), timeout=5))


def brute(n, edges):
    graph = [set() for _ in range(n)]
    for u, v in edges:
        graph[u].add(v)
        graph[v].add(u)
    good = set()

    def search(start, path, used):
        for v in graph[path[-1]]:
            if v == start and len(path) >= 3 and len(path) % 2:
                good.update(path)
            elif v > start and v not in used:
                search(start, path + [v], used | {v})

    for start in range(n):
        search(start, [start], {start})
    return n - len(good)


assert run(5, [(0, 1), (0, 2), (1, 2), (1, 3), (2, 4)]) == 2
count = 0
for n in range(1, 6):
    pairs = list(itertools.combinations(range(n), 2))
    for mask in range(1 << len(pairs)):
        edges = [edge for i, edge in enumerate(pairs) if mask >> i & 1]
        assert run(n, edges) == brute(n, edges), (n, edges)
        count += 1

rng = random.Random(1760)
for _ in range(400):
    n = rng.randrange(6, 10)
    edges = [edge for edge in itertools.combinations(range(n), 2)
             if rng.random() < 0.4]
    assert run(n, edges) == brute(n, edges), (n, edges)
    count += 1

n = 100000
path = [(i, i + 1) for i in range(n - 1)]
assert run(n, path) == n
assert run(n, path + [(n - 1, 0)]) == n
assert run(n, path + [(n - 2, 0)]) == 1
edges = [(i, (i + d) % n) for d in (1, 2, 3) for i in range(n)]
assert run(n, edges) == 0
print(f"Passed {count} brute-force comparisons and 4 maximum-size cases.")
