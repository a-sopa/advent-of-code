from pathlib import Path

def find_next(letter, remaining):
    count = 1

    for let in remaining:
        if (let == letter):
            return count
        count += 1

    return "ERROR"


line = Path(__file__).with_name("input.txt").read_text(encoding="utf-8").strip()

colors = "roygbvroygbvroygbvroygbvroygbvroygbvroygbvroygbv"
distance = 0
pos = 0

for letter in line:
    step = find_next(letter, colors[pos + 1:])
    distance += step
    pos = (pos + step) % 6

print(distance)