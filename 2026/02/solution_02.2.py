from collections import defaultdict

input = open('./input_02.txt', 'r')
lines = input.readlines()

waypoints = {
    'r': 0,
    'o': 1,
    'y': 2,
    'g': 3,
    'b': 4,
    'v': 5  
}
waypoints_list = ['r', 'o', 'y', 'g', 'b', 'v']
n = 6

occurrences = [0]*n

total = len(lines[0])
for c in lines[0]:
    occurrences[waypoints[c]] += 1

res = 0
curr = 0
for _ in range(total):
    wp = curr
    while occurrences[wp] == 0:
        wp = (wp-1) % n
    res += (wp - curr - 1) % n + 1
    occurrences[wp] -= 1
    curr = wp

print(res)