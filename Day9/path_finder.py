from pathlib import Path

DIRS = {"U": (-1, 0), "D": (1, 0), "L": (0, -1), "R": (0, 1)}
OPP = {"U": "D", "D": "U", "L": "R", "R": "L"}
SHAPES = {"|": {"U", "D"}, 
          "-": {"L", "R"}, 
          "F": {"D", "R"}, 
          "7": {"D", "L"}, 
          "L": {"U", "R"},
          "J": {"U", "L"}}

REV = {frozenset(v): k for k, v in SHAPES.items()}
TIMES = {"|": 2, "-": 3, "F": 5, "7": 7, "L": 11, "J": 13}


def calculate_print_time(line, column):
    return (1 + line-1 + 1000*(column-1))


total_print_time = 0
basegrid = []

input_path = Path(__file__).with_name("input.txt")
with open(input_path, "r", encoding="utf-8") as f:
    for line in f:
        if line.strip():
            basegrid.append(list(line.strip()))

H = len(basegrid)
W = len(basegrid[0])

changed = True
while changed:
    changed = False
    for r in range(H):
        for c in range(W):
            if basegrid[r][c] != ".":
                continue

            must = set()
            cant = set()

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

for r in range(H):
    for c in range(W):
        ch = basegrid[r][c]
        if ch in TIMES:
            total_print_time += TIMES[ch] * calculate_print_time(r + 1, c + 1)

print(total_print_time)