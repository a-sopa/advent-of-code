from pathlib import Path

def run_command(value, cmd):
    cmd = cmd.strip("[]")

    if cmd.startswith("*"):
        return value * int(cmd[1:])

    elif cmd.startswith("/"):
        return value // int(cmd[1:])

    elif "->" in cmd:
        a, b = cmd.split("->")
        return int(str(value).replace(a, b))

    elif cmd == "oct":
        return int(str(oct(value)[2:]))

    elif cmd == "bksp":
        return value // 10

    else:
        if value == 0:
            value = int(cmd)
        else:
            value = int(f"{value}{cmd}")

        return value

commands = Path(__file__).with_name("input.txt").read_text(encoding="utf-8").split()

reached = {0}
frontier = {0}

#Using BFS
for _ in range(3):
    next_frontier = set()
    for val in frontier:
        for cmd in commands:
            next = run_command(val, cmd)
            if next not in reached:
                reached.add(next)
                next_frontier.add(next)

    frontier = next_frontier

print(sum(reached))