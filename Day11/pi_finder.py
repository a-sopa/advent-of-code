from pathlib import Path

def get_value(token, acc):
    if token == "acc":
        return acc
    return int(token)

def sum_sub_acc(instruction, acc):
    val1 = get_value(instruction[2], acc)
    val2 = get_value(instruction[4], acc)
    if instruction[3] == '+':
        return val1 + val2
    elif instruction[3] == '-':
        return val1 - val2
    return 0

def check_condition(acc, instruction):
    val1 = get_value(instruction[6], acc) # Caso o lado esquerdo não seja sempre 'acc'
    val2 = get_value(instruction[8], acc)
    if instruction[7] == '>':
        return val1 > val2
    elif instruction[7] == '<':
        return val1 < val2
    return False

def parse_instruction(instruction, acc):
    if len(instruction) == 5:  # Ex: acc = acc + 5
        acc = sum_sub_acc(instruction, acc)
    elif len(instruction) == 9:  # Ex: acc = acc + 5 if acc > 10
        if check_condition(acc, instruction):
            acc = sum_sub_acc(instruction, acc)
    return acc

acc = 2026
input_path = Path(__file__).with_name("input.txt")
with open(input_path, "r", encoding="utf-8") as f:
    for line in f:
        tokens = line.split()
        if tokens:
            acc = parse_instruction(tokens, acc)

print("Acumulator:", acc)