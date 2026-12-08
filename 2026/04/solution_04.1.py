with open('./input_04.txt', 'r') as f:
  codes = [line.strip() for line in f]

def check_code(code):
  n = len(code)
  k = 0
  while k < n:
    k += 1
    c = list(code[:k])
    i = 0
    j = k
    while j < n:
      if code[j] != '?':
        if c[i] == '?':
          c[i] = code[j]
        elif c[i] != code[j]:
          break
      j += 1
      i = (i+1)%k
    if j >= n:
      break
  return k

res = 0
for code in codes:
  res += check_code(code)

print(res)