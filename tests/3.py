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

import sys
input = sys.stdin.readline

rand = randint(1, mod - 1)
def solve():
    p, q = LI()
    if 3 * p == 2 * q:
        print("Bob")
    else:
        if 3 * p - 2 * q > 0:
            if q - p > 0:
                print("Bob")
            else:
                print("Alice")
        else:
            if q - p < 0:
                print("Bob")
            else:
                print("Alice")
    return

if __name__ == "__main__":
    T = 1
    T = II()
    for _ in range(T):
        solve()
        # naive()