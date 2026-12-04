from pathlib import Path

def min_instructions(barcode):
    n = len(barcode)
    for p in range(1, n+1):
        valid = True
        for r in range(p):
            colors = {ch for ch in barcode[r::p] if ch != '?'}

            if len(colors) > 1:
                valid = False
                break

        if valid:
            return p

    return n


lines = Path(__file__).with_name("input.txt").read_text(encoding="utf-8").splitlines()
total = 0

for line in lines:
    if line.strip():
        total += min_instructions(line.strip())

print(total)

#Part2
giant_barcode = ""
for line in lines:
    giant_barcode += line

total_giant = min_instructions(giant_barcode)

print(total_giant)