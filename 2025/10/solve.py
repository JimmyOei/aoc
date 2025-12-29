#!/usr/bin/env python3
import pulp

def parse_line(line):
    i = line.index(']') + 2

    buttons = []
    while line[i] != '{':
        if line[i] == '(':
            i += 1
            button = []
            num_str = ""
            while line[i] != ')':
                if line[i].isdigit():
                    num_str += line[i]
                elif num_str:
                    button.append(int(num_str))
                    num_str = ""
                i += 1
            if num_str:
                button.append(int(num_str))
            buttons.append(button)
        i += 1

    i += 1
    target = []
    num_str = ""
    while i < len(line) and line[i] != '}':
        if line[i].isdigit():
            num_str += line[i]
        elif num_str:
            target.append(int(num_str))
            num_str = ""
        i += 1
    if num_str:
        target.append(int(num_str))

    return buttons, target

def solve_machine(buttons, target):
    num_buttons = len(buttons)
    num_counters = len(target)

    prob = pulp.LpProblem("MinButtonPresses", pulp.LpMinimize)

    x = [pulp.LpVariable(f"x{i}", lowBound=0, cat='Integer') for i in range(num_buttons)]

    prob += pulp.lpSum(x)

    for counter_idx in range(num_counters):
        prob += (
            pulp.lpSum(x[btn_idx] for btn_idx in range(num_buttons)
                      if counter_idx in buttons[btn_idx]) == target[counter_idx]
        )

    prob.solve(pulp.PULP_CBC_CMD(msg=0))

    if prob.status == pulp.LpStatusOptimal:
        return int(pulp.value(prob.objective))
    else:
        return -1

def main():
    with open('input.txt', 'r') as f:
        lines = f.read().strip().split('\n')

    total = 0
    for line in lines:
        buttons, target = parse_line(line)
        result = solve_machine(buttons, target)
        total += result

    print(f"Part 2: {total}")

if __name__ == "__main__":
    main()
