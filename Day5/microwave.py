from pathlib import Path

MAX_DIGITS = 9999

def run_command(value, cmd):
    cmd = cmd.strip("[]")

    if cmd.startswith("*"):
        new_value = value * int(cmd[1:])

        if new_value > MAX_DIGITS:
            return value
        
        return new_value

    elif cmd.startswith("/"):
        return value // int(cmd[1:])

    elif "->" in cmd:
        a, b = cmd.split("->")
        new_value = int(str(value).replace(a, b))

        if new_value > MAX_DIGITS:
            return value
        return new_value

    elif cmd == "oct":
        new_value = int(str(oct(value)[2:]))

        if new_value > MAX_DIGITS:
            return value
        return new_value

    elif cmd == "bksp":
        return value // 10

    else:
        if value == 0:
            value = int(cmd)
        else:
            new_value = int(f"{value}{cmd}")
            if new_value <= MAX_DIGITS:
                return new_value

        return value

commands = Path(__file__).with_name("input.txt").read_text(encoding="utf-8").split()

reached = {0}
frontier = {0}

#Using BFS
while (frontier):
    next_frontier = set()
    for val in frontier:
        for cmd in commands:
            next = run_command(val, cmd)
            if next not in reached:
                reached.add(next)
                next_frontier.add(next)

    frontier = next_frontier

print(sum(reached))