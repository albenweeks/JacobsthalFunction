"""Check explicit gaps between consecutive integers coprime to a primorial."""
import argparse
import json
from math import gcd, isqrt, prod
from pathlib import Path


def first_primes(count):
    primes = []
    candidate = 2
    while len(primes) < count:
        limit = isqrt(candidate)
        if all(candidate % p for p in primes if p <= limit):
            primes.append(candidate)
        candidate = 3 if candidate == 2 else candidate + 2
    return primes


def check(row):
    index, gap = row['index'], row['gap']
    left = int(row['left'])
    if type(index) is not int or index < 1 or type(gap) is not int or gap < 2:
        raise ValueError('expected a positive index and gap of at least two')
    primes = first_primes(index)
    modulus = prod(primes)
    if not 0 <= left < modulus:
        raise ValueError(f'index {index}: left endpoint outside canonical range')
    if gcd(left, modulus) != 1 or gcd(left + gap, modulus) != 1:
        raise ValueError(f'index {index}: an endpoint is covered')
    for offset in range(1, gap):
        if gcd(left + offset, modulus) == 1:
            raise ValueError(f'index {index}: uncovered interior offset {offset}')
    print(f'h({index}) >= {gap}  (last prime {primes[-1]}, {gap - 1} covered integers)')


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('file', type=Path, nargs='?',
                        default=Path(__file__).with_name('gaps.json'))
    rows = json.loads(parser.parse_args().file.read_text())
    if not rows:
        raise ValueError('empty certificate list')
    for row in rows:
        check(row)


if __name__ == '__main__':
    main()
