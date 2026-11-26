import random


def miller_rabin(n):
    if n < 2:
        return False
    if n == 2 or n == 3:
        return True
    if n % 2 == 0:
        return False

    s = 0
    t = n - 1
    while t % 2 == 0:
        s += 1
        t //= 2

    for _ in range(40):
        b = random.randrange(0,n-3) + 2
        x = pow(b, t, n)
        if x == 1 or x == n - 1:
            continue
        for _ in range(s - 1):
            x = x * x % n
            if x == n - 1:
                break
        else:
            return False
    return True


def main():
    try:
        n = int(input("n = "))
    except ValueError:
        print("scrie bine domne")
        return

    if miller_rabin(n):
        print("probabil e prim")
    else:
        print("nu e prim :(")


if __name__ == "__main__":
    main()
