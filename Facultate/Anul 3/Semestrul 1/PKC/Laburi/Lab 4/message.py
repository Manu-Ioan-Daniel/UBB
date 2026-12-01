import random

# (i) Setting: alfabetul de 27 de caractere (spatiu + A-Z)
ALPHABET = " ABCDEFGHIJKLMNOPQRSTUVWXYZ"
N_CHAR = 27
K, L = 2, 3  # lungime bloc plaintext (k=2) si ciphertext (l=3)


def is_prime(x):
    if x < 2:
        return False
    for i in range(2, int(x**0.5) + 1):
        if x % i == 0:
            return False
    return True


def block_to_int(block):
    val = 0
    for ch in block:
        val = val * N_CHAR + ALPHABET.index(ch)
    return val


def int_to_block(val, length):
    res = []
    for _ in range(length):
        res.append(ALPHABET[val % N_CHAR])
        val //= N_CHAR
    return "".join(reversed(res))


# (ii) Generare cheie publica (n) si privata (p, q) cu 27^k < n < 27^l
def generate_keys():
    low, high = N_CHAR**K, N_CHAR**L  # 729 < n < 19683
    primes = [x for x in range(11, high // 11) if x % 4 == 3 and is_prime(x)]
    while True:
        p, q = random.sample(primes, 2)
        n = p * q
        if low < n < high:
            return n, (p, q)


# (iii) Criptare cu validare plaintext
def encrypt(plaintext, n):
    text = plaintext.upper()
    if not text or any(ch not in ALPHABET for ch in text):
        raise ValueError("Plaintext invalid! Foloseste doar A-Z si spatiu.")

    if len(text) % K != 0:
        text += " " * (K - len(text) % K)

    cipher = ""
    for i in range(0, len(text), K):
        m = block_to_int(text[i:i + K])
        c = pow(m, 2, n)
        cipher += int_to_block(c, L)
    return cipher


# (iv) Decriptare cu validare ciphertext
def decrypt(ciphertext, private_key):
    p, q = private_key
    n = p * q
    text = ciphertext.upper()

    if not text or len(text) % L != 0 or any(ch not in ALPHABET for ch in text):
        raise ValueError("Ciphertext invalid!")

    # Invers modular pentru TCR: yp * p + yq * q = 1
    yp = pow(p, -1, q)
    yq = (1 - yp * p) // q

    result = []
    for i in range(0, len(text), L):
        c = block_to_int(text[i:i + L])
        if c >= n:
            raise ValueError(f"Bloc invalid: valoare {c} >= n ({n}).")

        mp = pow(c, (p + 1) // 4, p)
        mq = pow(c, (q + 1) // 4, q)

        r1 = (yp * p * mq + yq * q * mp) % n
        r2 = (-r1) % n
        r3 = (yp * p * mq - yq * q * mp) % n
        r4 = (-r3) % n

        # Pastram doar radacinile care incape in blocul de lungime k (< 27^k)
        valid = [int_to_block(r, K) for r in {r1, r2, r3, r4} if r < N_CHAR**K]
        result.append(valid)

    return result


# Test rapid
if __name__ == "__main__":
    pub, priv = generate_keys()
    print(f"Public key (n): {pub} | Private key (p, q): {priv}")

    msg = input("Plaintext: ")
    enc = encrypt(msg, pub)
    print(f"Ciphertext: '{enc}'")

    dec = decrypt(enc, priv)
    print("Decriptare pe blocuri:", dec)