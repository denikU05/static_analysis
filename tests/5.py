import heapq
import math
import sys, io, os
from collections import defaultdict, deque


for _ in range(int(input())):
    '''
    some
    doctring
    '''
    n = int(input())
    arr = list(map(int, input().split()))
    zeros = arr.count(0)
    # some comment
    ones = arr.count(1)
    if zeros == 0:
        print('NO')
        continue
    if zeros == 1:
        print('YES')
        continue
    if ones >= 1:
        print('YES')
    else:
        print('NO')
