from collections import Counter
from collections.abc import Iterable
import math
from pathlib import Path


def find_most_common_ids(num_ids_to_find: int, ids: Iterable[int]) -> list[int]:
    """Return the `num_ids_to_find` most frequent IDs from `ids`."""
    counts = Counter(ids)
    return [id_val for id_val, _ in counts.most_common(num_ids_to_find)]


def solve_from_file(filepath: str | Path, num_ids_to_find: int = 3) -> int:
    """Stream IDs from a file (one per line) and return the product of the most common ones."""
    with open(filepath, "r", encoding="utf-8") as f:
        ids = (int(line) for line in f if line.strip())
        most_common = find_most_common_ids(num_ids_to_find, ids)
    return math.prod(most_common)


if __name__ == "__main__":
    example = [
        57, 57, 55, 57, 76, 78, 57, 45, 43, 78, 43,
        76, 43, 78, 57, 45, 57, 76, 43, 43, 76,
    ]
    top_ids = find_most_common_ids(3, example)
    print(f"Example top 3: {top_ids} -> product: {math.prod(top_ids)}")

    input_path = Path(__file__).with_name("input.txt")
    if input_path.exists():
        print(f"Input answer: {solve_from_file(input_path, 3)}")
