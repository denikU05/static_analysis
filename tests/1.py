import sys
input = sys.stdin.readline

def main():
    p, q = map(int, input().split())
    m = 3 * p - 2 * q
    if m < 0:
        print("Alice")
        return 0
    if m < min(p, q):
        print("Bob")
        return 0
    print("Alice")

# 3(p - m) = 2(q - m)
# 3p - 3m = 2q - 2m
# 3p - 2q == m


if __name__ == '__main__':
    t = int(input())
    for i in range(t):
        main()