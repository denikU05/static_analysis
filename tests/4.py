import sys
input = sys.stdin.readline

def main():
    t = int(input())
    p = list(map(int, input().split()))
    arr = list(map(int, input().split()))
    narr = [arr[0]]
    for i in arr:
        if narr[-1] != i:
            narr.append(i)
    #print(*narr)
    i = 0
    j = 0
    while i < t and j < len(narr):
        if p[i] == narr[j]:
            j += 1
        i += 1
    if j == len(narr):
        print("YES")
    else:
        print("NO")



if __name__ == '__main__':
    t = int(input())
    for i in range(t):
        main()