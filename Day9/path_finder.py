from collections import deque
from pathlib import Path

DIRS = {"U": (-1, 0), "D": (1, 0), "L": (0, -1), "R": (0, 1)}
OPP = {"U": "D", "D": "U", "L": "R", "R": "L"}
SHAPES = {
    "|": {"U", "D"},
    "-": {"L", "R"},
    "F": {"D", "R"},
    "7": {"D", "L"},
    "L": {"U", "R"},
    "J": {"U", "L"},
}
REV = {frozenset(v): k for k, v in SHAPES.items()}
TIMES = {"|": 2, "-": 3, "F": 5, "7": 7, "L": 11, "J": 13}


def calculate_print_time(line, column):
    return 1 + (line - 1) + 1000 * (column - 1)


def board_print_time(grid):
    total = 0
    for r, row in enumerate(grid):
        for c, ch in enumerate(row):
            if ch in TIMES:
                total += TIMES[ch] * calculate_print_time(r + 1, c + 1)
    return total


# --- Union-Find (DSU) para evitar mini-loops isolados ---
def find(parent, x):
    while parent[x] != x:
        parent[x] = parent[parent[x]]
        x = parent[x]
    return x


def union(parent, size, a, b):
    ra, rb = find(parent, a), find(parent, b)
    if ra == rb:
        return False  # já estavam ligados -> fecha um ciclo!
    if size[ra] < size[rb]:
        ra, rb = rb, ra
    parent[rb] = ra
    size[ra] += size[rb]
    return True


def valid_options(grid, r, c, H, W, parent):
    must = set()
    cant = set()
    for d, (dr, dc) in DIRS.items():
        nr, nc = r + dr, c + dc
        if not (0 <= nr < H and 0 <= nc < W) or grid[nr][nc] == "#":
            cant.add(d)
        elif grid[nr][nc] != ".":
            if OPP[d] in SHAPES[grid[nr][nc]]:
                must.add(d)
            else:
                cant.add(d)

    if len(must) > 2 or len(cant) > 2:
        return []

    return [ch for ch, dirs in SHAPES.items() if must <= dirs and not (dirs & cant)]


def place_tile(grid, r, c, ch, W, parent, size, components):
    grid[r][c] = ch
    u = r * W + c
    for d in SHAPES[ch]:
        dr, dc = DIRS[d]
        nr, nc = r + dr, c + dc
        if grid[nr][nc] != ".":
            v = nr * W + nc
            if union(parent, size, u, v):
                components -= 1
            elif components > 1:
                return None  
    return components


def solve_part2(grid, H, W, parent, size, components):
    q = deque((r, c) for r in range(H) for c in range(W) if grid[r][c] == ".")
    in_q = set(q)

    while q:
        r, c = q.popleft()
        in_q.discard((r, c))
        if grid[r][c] != ".":
            continue

        opts = valid_options(grid, r, c, H, W, parent)
        if not opts:
            return None
        if len(opts) == 1:
            components = place_tile(grid, r, c, opts[0], W, parent, size, components)
            if components is None:
                return None
            for dr, dc in DIRS.values():
                nr, nc = r + dr, c + dc
                if 0 <= nr < H and 0 <= nc < W and grid[nr][nc] == "." and (nr, nc) not in in_q:
                    q.append((nr, nc))
                    in_q.add((nr, nc))

    best = None
    best_opts = None
    for r in range(H):
        for c in range(W):
            if grid[r][c] == ".":
                opts = valid_options(grid, r, c, H, W, parent)
                if not opts:
                    return None
                if best_opts is None or len(opts) < len(best_opts):
                    best = (r, c)
                    best_opts = opts

    if best is None:
        return grid if components == 1 else None

    r, c = best
    for ch in best_opts:
        new_grid = [row[:] for row in grid]
        new_parent = parent[:]
        new_size = size[:]
        new_comp = place_tile(new_grid, r, c, ch, W, new_parent, new_size, components)
        if new_comp is None:
            continue
        res = solve_part2(new_grid, H, W, new_parent, new_size, new_comp)
        if res is not None:
            return res

    return None



basegrid = []
input_path = Path(__file__).with_name("input.txt")
with open(input_path, "r", encoding="utf-8") as f:
    for line in f:
        if line.strip():
            basegrid.append(list(line.strip()))

H = len(basegrid)
W = len(basegrid[0])

# --- Parte 1 ---
changed = True
while changed:
    changed = False
    for r in range(H):
        for c in range(W):
            if basegrid[r][c] != ".":
                continue
            must, cant = set(), set()
            for d, (dr, dc) in DIRS.items():
                nr, nc = r + dr, c + dc
                if not (0 <= nr < H and 0 <= nc < W) or basegrid[nr][nc] == "#":
                    cant.add(d)
                elif basegrid[nr][nc] != ".":
                    if OPP[d] in SHAPES[basegrid[nr][nc]]:
                        must.add(d)
                    else:
                        cant.add(d)
            if len(must) == 2:
                basegrid[r][c] = REV[frozenset(must)]
                changed = True
            elif len(cant) == 2:
                basegrid[r][c] = REV[frozenset(DIRS.keys() - cant)]
                changed = True

print("Part 1:", board_print_time(basegrid))

# --- Part 2 ---
parent = list(range(H * W))
size = [1] * (H * W)
components = sum(ch != "#" for row in basegrid for ch in row)

for r in range(H):
    for c in range(W):
        ch = basegrid[r][c]
        if ch in SHAPES:
            u = r * W + c
            for d in ("R", "D"):  
                if d in SHAPES[ch]:
                    dr, dc = DIRS[d]
                    nr, nc = r + dr, c + dc
                    if 0 <= nr < H and 0 <= nc < W and basegrid[nr][nc] in SHAPES:
                        if OPP[d] in SHAPES[basegrid[nr][nc]]:
                            if union(parent, size, u, nr * W + nc):
                                components -= 1

solved_grid = solve_part2(basegrid, H, W, parent, size, components)
print("Part 2:", board_print_time(solved_grid))