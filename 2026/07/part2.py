from fractions import Fraction


input = open('./input.txt', 'r')
lines = input.readlines()

pos = {}
eqs = []
for line in lines:
    parts = line.split()
    if parts[2] == 'at':
        x, y = parts[3].split(',')
        pos[parts[0]] = (int(x), int(y))
    elif parts[3] == 'from':
        dx, dy = parts[2].split(',')
        eqs.append(({parts[0]: 1, parts[4]: -1}, (int(dx), int(dy))))
    else:
        eqs.append(({parts[0]: 2, parts[3]: -1, parts[5]: -1}, (0, 0)))

def solve(axis, target):
    pivots = {}
    for coefs, rhs in eqs:
        row = {}
        val = Fraction(rhs[axis])
        for k, c in coefs.items():
            if k in pos:
                val -= c * pos[k][axis]
            else:
                row[k] = row.get(k, 0) + c

        for k in list(row.keys()):
            if k in pivots:
                c = row.pop(k)
                prow, pval = pivots[k]
                for k2, v in prow.items():
                    row[k2] = row.get(k2, 0) - c * v
                val -= c * pval

        row = {k: v for k, v in row.items() if v != 0}
        if len(row) == 0:
            continue

        var = next(iter(row))
        c = Fraction(row.pop(var))
        row = {k: v / c for k, v in row.items()}
        val /= c

        for p in pivots:
            prow, pval = pivots[p]
            if var in prow:
                g = prow.pop(var)
                for k, v in row.items():
                    prow[k] = prow.get(k, 0) - g * v
                pivots[p] = (prow, pval - g * val)

        pivots[var] = (row, val)

    row, val = pivots[target]
    if any(v != 0 for v in row.values()):
        print(target, 'not determined')
    return val

x = solve(0, 'X')
y = solve(1, 'X')
print(f'{x},{y}')