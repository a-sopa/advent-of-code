from pathlib import Path

def parse_line(tokens):
    if tokens[2] == "acc":
        op_type = "ADD"        # acc = acc + C
        const_val = int(tokens[4])
    else:
        op_type = "SUB_FROM"   # acc = C - acc
        const_val = int(tokens[2])

    if len(tokens) == 9:
        cond_op = tokens[7]    # '>' ou '<'
        cond_limit = int(tokens[8])
    else:
        cond_op = None
        cond_limit = None

    return (op_type, const_val, cond_op, cond_limit)

def intersect(low, high, cond_op, limit, want_true):
    """Interseta o intervalo fechado [low, high] com a condição (verdadeira ou falsa)."""
    if cond_op == '>':
        if want_true:
            low = max(low, limit + 1)   # x > limit  => x >= limit + 1
        else:
            high = min(high, limit)     # not (x > limit) => x <= limit
    elif cond_op == '<':
        if want_true:
            high = min(high, limit - 1) # x < limit  => x <= limit - 1
        else:
            low = max(low, limit)       # not (x < limit) => x >= limit

    return (low, high) if low <= high else None

def merge_intervals(intervals):
    """Funde intervalos sobrepostos ou adjacentes para manter a lista compacta."""
    if not intervals:
        return []
    intervals.sort()
    merged = [intervals[0]]
    for low, high in intervals[1:]:
        prev_low, prev_high = merged[-1]
        if low <= prev_high + 1:
            merged[-1] = (prev_low, max(prev_high, high))
        else:
            merged.append((low, high))
    return merged

def solve_part2(instructions, final_target=2026):
    # Começamos com o intervalo único [2026, 2026]
    intervals = [(final_target, final_target)]

    for op_type, const_val, cond_op, cond_limit in reversed(instructions):
        next_intervals = []

        for low, high in intervals:
            # Calcular o intervalo anterior caso a operação tenha sido executada
            if op_type == "ADD":
                exec_low, exec_high = low - const_val, high - const_val
            else:  # SUB_FROM: C - [low, high] = [C - high, C - low]
                exec_low, exec_high = const_val - high, const_val - low

            if cond_op is None:
                next_intervals.append((exec_low, exec_high))
            else:
                # Ramo 1: Condição Verdadeira (operação executada)
                valid_true = intersect(exec_low, exec_high, cond_op, cond_limit, True)
                if valid_true:
                    next_intervals.append(valid_true)

                # Ramo 2: Condição Falsa (operação ignorada, intervalo mantém-se [low, high])
                valid_false = intersect(low, high, cond_op, cond_limit, False)
                if valid_false:
                    next_intervals.append(valid_false)

        intervals = merge_intervals(next_intervals)

    return sum(high - low + 1 for low, high in intervals)

input_path = Path(__file__).with_name("input.txt")
instructions = []
with open(input_path, "r", encoding="utf-8") as f:
    for line in f:
        tokens = line.split()
        if tokens:
            instructions.append(parse_line(tokens))

print("Total de location IDs:", solve_part2(instructions, 2026))