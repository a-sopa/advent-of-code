from pathlib import Path
from collections import Counter

def find_next(letter, remaining):
    count = 1

    for let in remaining:
        if (let == letter):
            return count
        count += 1

    return "ERROR"

def max_distance(line):
    colors = "roygbv"
    counts = Counter(line)
    pos = 0
    total = 0

    for _ in range(len(line)):
        for d in (6, 5, 4, 3, 2, 1):
            next = (pos + d) % 6
            c = colors[next]
            if counts[c] > 0:
                counts[c] -= 1
                total += d
                pos = next
                break

    return total

line = Path(__file__).with_name("input.txt").read_text(encoding="utf-8").strip()

colors = "roygbvroygbvroygbvroygbvroygbvroygbvroygbvroygbv"
distance = 0
pos = 0

for letter in line:
    step = find_next(letter, colors[pos + 1:])
    distance += step
    pos = (pos + step) % 6

max_dist = max_distance(line)

print(distance)
print(max_dist)