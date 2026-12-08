from itertools import product

buttons = {
  '[*8]': lambda x : x*8,
  '[oct]': lambda x : int(oct(x)[2:]),
  '[0->9]': lambda x : int("".join(['9' if y == '0' else y for y in str(x)])),
  '[*7]': lambda x : x*7,
  '[/2]': lambda x : x//2,
  '[1->9]': lambda x : int("".join(['9' if y == '1' else y for y in str(x)])),
  '[bksp]': lambda x : 0 if len(str(x)) == 1 else int(str(x)[:-1]),
  '[3]': lambda x : 3 if x == 0 else int(str(x)+'3'),
  '[2]': lambda x : 2 if x == 0 else int(str(x)+'2')
}

n = 3

nums = set()
for i in range(1, n+1):
  for combo in product(buttons, repeat=i):
    x = 0
    for b in combo:
      x = buttons[b](x)
    nums.add(x)

res = sum(nums)
print(res)