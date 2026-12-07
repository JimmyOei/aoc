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
n = 6

res = 0
curr = 'r'

for c in lines[0]:
    res += (waypoints[c] - waypoints[curr] - 1) % n + 1
    curr = c

print(res)