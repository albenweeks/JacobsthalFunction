"""Replay the two deterministic searches with the search.cpp executable."""
import argparse
import json
from math import gcd, prod
from pathlib import Path
import subprocess

from verify import check, first_primes


def exterior_holes(left, modulus, start, step, count):
    holes = []
    offset = start
    while len(holes) < count:
        if gcd(left + offset, modulus) == 1:
            holes.append(offset)
        offset += step
    return holes


def initial_board(row, primes):
    seed = row['seed']
    k, gap, left = seed['index'], seed['gap'], int(seed['left'])
    reserve = len(primes) - k
    modulus = prod(primes[:k])
    before = exterior_holes(left, modulus, 0, -2, reserve + 1)
    after = exterior_holes(left, modulus, gap, 2, reserve + 1)
    best_gap, i = max((after[reserve - i] - before[i], i) for i in range(reserve + 1))
    start = before[i]
    residues = [(-(left + start + 2) * pow(2, -1, p)) % p for p in primes[1:k]]
    holes = before[:i] + after[:reserve - i]
    residues.extend(((h - start) // 2 - 1) % p for h, p in zip(holes, primes[k:]))
    return best_gap, residues


def integer_witness(primes, residues, gap):
    left, modulus = 1, 2
    for p, r in zip(primes[1:], residues):
        left += modulus * (((-2 * (r + 1) - left) * pow(modulus, -1, p)) % p)
        modulus *= p
    right = left + gap
    while gcd(left, modulus) > 1:
        left -= 1
    while gcd(right, modulus) > 1:
        right += 1
    return left % modulus, right - left


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('executable', type=Path)
    args = parser.parse_args()
    for row in json.loads(Path(__file__).with_name('gaps.json').read_text()):
        primes = first_primes(row['index'])
        gap, residues = initial_board(row, primes)
        header = f"{row['index']} {gap} {row['random_seed']} {row['epochs']}"
        lines = [header] + [f'{p} {r}' for p, r in zip(primes[1:], residues)]
        result = subprocess.run([args.executable.resolve()], input='\n'.join(lines) + '\n',
                                capture_output=True, text=True, check=True)
        final_gap, *final_residues = map(int, result.stdout.split())
        if len(final_residues) != len(primes) - 1:
            raise ValueError('incomplete residue vector from search')
        measured = integer_witness(primes, final_residues, final_gap)
        if measured != (int(row['left']), row['gap']):
            raise ValueError(f"index {row['index']}: search produced a different certificate")
        check(row)


if __name__ == '__main__':
    main()
