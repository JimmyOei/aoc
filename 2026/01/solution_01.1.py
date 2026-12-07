from collections import defaultdict


input = open('./input_01.txt', 'r')
lines = input.readlines()

nums = defaultdict(int)

for line in lines:
    nums[int(line)] += 1

sorted_occs = sorted(nums.items(), key=lambda x : x[1])

print(sorted_occs[-3:])

res = 1
for k, v in sorted_occs[-3:]:
    res *= k
print(res)