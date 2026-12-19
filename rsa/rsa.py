"""RSA pedagogique : generation de cles, chiffrement, dechiffrement.

Arithmetique modulaire a la main : test de Miller-Rabin, algorithme d'Euclide
etendu, exponentiation rapide. Projet d'apprentissage : sans padding, donc
NE PAS utiliser pour proteger de vraies donnees.
"""
import random
from math import gcd


def is_probable_prime(n, rounds=40):
    if n < 2:
        return False
    for p in (2, 3, 5, 7, 11, 13, 17, 19, 23, 29):
        if n % p == 0:
            return n == p
    d, s = n - 1, 0
    while d % 2 == 0:
        d //= 2
        s += 1
    for _ in range(rounds):
        a = random.randrange(2, n - 1)
        x = pow(a, d, n)
        if x in (1, n - 1):
            continue
        for _ in range(s - 1):
            x = pow(x, 2, n)
            if x == n - 1:
                break
        else:
            return False
    return True


def random_prime(bits):
    while True:
        c = random.getrandbits(bits) | (1 << (bits - 1)) | 1
        if is_probable_prime(c):
            return c


def egcd(a, b):
    if b == 0:
        return a, 1, 0
    g, x, y = egcd(b, a % b)
    return g, y, x - (a // b) * y


def mod_inverse(e, phi):
    g, x, _ = egcd(e, phi)
    if g != 1:
        raise ValueError("pas d'inverse modulaire")
    return x % phi


def generate_keys(bits=512, e=65537):
    while True:
        p, q = random_prime(bits), random_prime(bits)
        if p == q:
            continue
        phi = (p - 1) * (q - 1)
        if gcd(e, phi) == 1:
            return (e, p * q), (mod_inverse(e, phi), p * q)


def encrypt(message, public_key):
    e, n = public_key
    m = int.from_bytes(message.encode("utf-8"), "big")
    if m >= n:
        raise ValueError("message trop long pour cette taille de cle")
    return pow(m, e, n)


def decrypt(cipher, private_key):
    d, n = private_key
    m = pow(cipher, d, n)
    return m.to_bytes((m.bit_length() + 7) // 8, "big").decode("utf-8")


if __name__ == "__main__":
    pub, priv = generate_keys()
    texte = "Bonjour RSA"
    c = encrypt(texte, pub)
    print("Chiffre :", c)
    print("Dechiffre :", decrypt(c, priv))
