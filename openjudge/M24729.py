s = input().strip()
pre = []
post = []
stack = []
for i, c in enumerate(s):
    if c.isupper():
        pre.append(c)
        if i + 1 < len(s) and s[i + 1] == '(':
            stack.append(c)
        else:
            post.append(c)
    elif c == ')':
        post.append(stack.pop())
print(''.join(pre))
print(''.join(post))