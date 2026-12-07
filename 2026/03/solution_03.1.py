with open('./input_03.txt', 'r') as f:
    grid = [line.strip() for line in f]

n = len(grid)
m = len(grid[0])

def check_square(i, j, k):
    if i+k >= m or j+k >= n:
        return False

    return grid[i][j] == grid[i+k][j] == grid[i][j+k] == grid[i+k][j+k] == '#'

res = 0
for i in range(m):
    for j in range(n):
        if grid[i][j] == '#':
            for k in range(1, n-j):
                if check_square(i, j, k):
                    res += 1

print(res)