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

s = [0]
nums = set()
while len(s) > 0:
  x = s.pop()
  if x in nums:
    continue
  nums.add(x)

  for b in buttons:
    y = buttons[b](x)

    if y <= 9999 and y not in nums:
      s.append(y)

res = sum(nums)
print(res)