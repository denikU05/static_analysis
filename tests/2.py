# snippet: cf_
# Last Modified: 2026-02-11

import math
from collections import deque, defaultdict
from itertools import accumulate
from bisect import bisect_left, bisect_right
from heapq import heappop, heappush
from random import randint

def II(): return int(input())
def LI(): return list(map(int,input().split()))
def LI_1(): return [int(x) - 1 for x in input().split()]
def SI(): return input()
def LS(): return list(input().split())

mod = 998244353
inf = 1 << 61
EPS = 10 ** -6

# import sys
# input = sys.stdin.readline

rand = randint(1, mod - 1)
def op(x, y):
    return x[0] + max(y[0] - x[1], 0), max(x[1] - y[0], 0) + y[1]

def solve():
    N = II()
    x = y = (0, 0)
    S = SI()
    for s in S:
        if s == "(":
            x = op(x, (0, 1))
        elif s == ")":
            x = op(x, (1, 0))
        elif s == "[":
            y = op(y, (0, 1))
        else:
            y = op(y, (1, 0))
    a, b = x
    c, d = y
    ans = 0
    ans += (a + c) // 2
    ans += (b + d) // 2
    e = (a + c) % 2
    f = (b + d) % 2
    if e == f == 1:
        r = -1
        l = 0
        x = 0
        y = 0
        for i, c in enumerate(S):
            if c == "(":
                x += 1
            elif c == ")":
                x -= 1
                if x < 0:
                    x = 0
                    r = i
            elif c == "[":
                y += 1
            else:
                y -= 1
                if y < 0:
                    y = 0
                    r = i
        for i in range(len(S))[::-1]:
            c = S[i]
            if c == "(":
                x += 1
                if x > 0:
                    x = 0
                    l = i
            elif c == ")":
                x -= 1
            elif c == "[":
                y += 1
                if y > 0:
                    y = 0
                    l = i
            else:
                y -= 1
        if l < r:
            ans += 1
        else:
            ans += 2

    else:
        assert e == f == 0
    print(ans)
    return

if __name__ == "__main__":
    T = 1
    T = II()
    for _ in range(T):
        solve()
        # naive()