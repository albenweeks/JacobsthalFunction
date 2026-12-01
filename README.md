# JacobsthalFunction
Solver and Certificates for h(65)-h(71)

## Additional primorial gap certificates

For the product $P_k$ of the first $k$ primes, let $h(k)$ be the greatest distance between consecutive integers coprime to $P_k$. Each row of `certificates/gaps.json` gives a left endpoint $a$ and a gap $g$. Both endpoints $a$ and $a+g$ are coprime to $P_k$, and every intervening integer has a common factor with $P_k$. This proves the following lower bounds.

| $k$ | Last prime | Gap $g$ | Consecutive covered integers |
| ---: | ---: | ---: | ---: |
| 90 | 463 | 1,650 | 1,649 |
| 300 | 1,987 | 8,296 | 8,295 |

Verify the certificates with Python 3.8 or later from the repository root. The verifier generates the primes and checks every gcd using integer arithmetic.

```sh
python3 certificates/verify.py
```

The searches start from Alben Weeks’s archived index-71 certificate of gap 1,298 and index-200 certificate of gap 5,146 (searched at 5,140). First, assign one new prime to each exterior hole, choosing how many holes to take on either side. At index 300 this gives a gap of 6,264, the largest obtained this way from all eight index-200 certificates in the release. The search then moves prime residue classes to cover longer intervals. The resulting improvement over that initialization is 2,032. At index 90 the same initialization gives 1,458. These finite witnesses leave the maximal gaps and the asymptotic question open. [Weeks’s source release](https://github.com/albenweeks/JacobsthalFunction/releases/tag/v1.0-paper) · [Erdős problem 687](https://www.erdosproblems.com/687)

To replay both searches, build the C++17 program and run the Python driver. The JSON records the seed endpoints, random seeds, and iteration limits. At each trial the search shifts and extends the interval, picks an uncovered position, and changes one prime’s residue to cover it. The score favors covering more new positions than are lost, with randomized tie-breaking and a penalty on recently moved primes. The driver reconstructs the integer endpoint by the Chinese remainder theorem and checks that the result matches the stored certificate.

```sh
c++ -O3 -std=c++17 certificates/search.cpp -o /tmp/primorial-gap-search
python3 certificates/replay.py /tmp/primorial-gap-search
```
