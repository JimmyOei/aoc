with open('./input_03.txt', 'r') as f:
    grid = [line.strip() for line in f]

n = len(grid)
m = len(grid[0])

trees = {
    (x, y)
    for y, row in enumerate(grid)
    for x, cell in enumerate(row)
    if cell == '#'
}

def get_square(a, b, sign):
    x1, y1 = a
    x2, y2 = b

    dx = x2 - x1
    dy = y2 - y1

    px = sign * dy
    py = -sign * dx

    c = (x2 + px, y2 + py)
    d = (x1 + px, y1 + py)

    if c not in trees or d not in trees:
        return None

    return tuple(sorted((a, b, c, d)))


squares = set()
tree_list = list(trees)

for i in range(len(tree_list)):
    for j in range(i + 1, len(tree_list)):
        a, b = tree_list[i], tree_list[j]

        for sign in (1, -1):
            square = get_square(a, b, sign)

            if square is not None:
                squares.add(square)

print(len(squares))