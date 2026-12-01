import heapq
import math
from collections import Counter
from collections.abc import Iterable
from pathlib import Path


def count_ids_from_file(filepath: str | Path) -> Counter[int]:
    """Stream IDs from a file (one per line) and return their frequency Counter."""
    with open(filepath, "r", encoding="utf-8") as f:
        return Counter(int(line) for line in f if line.strip())


def find_common_ids(
    counts: Counter[int], num_ids_to_find: int = 3, *, most_common: bool = True
) -> list[int]:
    """Return the `num_ids_to_find` most or least frequent IDs from `counts`."""
    if most_common:
        pairs = counts.most_common(num_ids_to_find)
    else:
        pairs = heapq.nsmallest(num_ids_to_find, counts.items(), key=lambda item: item[1])
    return [id_val for id_val, _ in pairs]


def solve(counts: Counter[int], num_ids_to_find: int = 3) -> tuple[int, int]:
    """Return (part1_product, part2_product) from a precomputed Counter."""
    most = find_common_ids(counts, num_ids_to_find, most_common=True)
    least = find_common_ids(counts, num_ids_to_find, most_common=False)
    return math.prod(most), math.prod(least)


if __name__ == "__main__":
    example = [
        57, 57, 55, 57, 76, 78, 57, 45, 43, 78, 43,
        76, 43, 78, 57, 45, 57, 76, 43, 43, 76,
    ]
    ex_part1, ex_part2 = solve(Counter(example))
    print(f"Example -> Part 1: {ex_part1} | Part 2: {ex_part2}")

    input_path = Path(__file__).with_name("input.txt")
    if input_path.exists():
        counts = count_ids_from_file(input_path)
        part1, part2 = solve(counts)
        print(f"Input   -> Part 1: {part1} | Part 2: {part2}")