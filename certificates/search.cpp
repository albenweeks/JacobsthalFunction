// Read an odd-position covering, extend it by local search, and print the best board.
#include <algorithm>
#include <cstdint>
#include <iostream>
#include <numeric>
#include <random>
#include <vector>

class Cover {
public:
    Cover(const std::vector<int>& primes, const std::vector<int>& initial, int length,
          int shift, std::uint32_t seed)
        : primes_(primes), residues_(primes.size()), count_(length), owners_(length),
          unique_(primes.size()), last_move_(primes.size(), -10000), holes_(length),
          hole_index_(length), rng_(seed) {
        std::iota(holes_.begin(), holes_.end(), 0);
        std::iota(hole_index_.begin(), hole_index_.end(), 0);
        for (int j = 0; j < static_cast<int>(primes.size()); ++j) {
            const int p = primes[j];
            add(j, ((initial[j] + shift) % p + p) % p);
        }
    }

    bool repair(int limit) {
        for (int step = 0; step < limit && !holes_.empty(); ++step) {
            const int hole = holes_[rng_() % holes_.size()];
            const bool diversify = rng_() % 100 < 4;
            int best_score = -1000000;
            int choice = 0;
            for (int j = 0; j < static_cast<int>(primes_.size()); ++j) {
                const int residue = hole % primes_[j];
                int gain = 0;
                for (int i = residue; i < static_cast<int>(count_.size()); i += primes_[j]) {
                    if (count_[i] == 0) ++gain;
                }
                const int improvement = gain - unique_[j];
                if (improvement == static_cast<int>(holes_.size())) {
                    remove(j);
                    add(j, residue);
                    return true;
                }
                int score = 300 * improvement + static_cast<int>(rng_() % 240);
                if (last_move_[j] + 10 + static_cast<int>(rng_() % 10) > step) score -= 550;
                if (diversify) score += static_cast<int>(rng_() % 850);
                if (score > best_score) {
                    best_score = score;
                    choice = j;
                }
            }
            remove(choice);
            add(choice, hole % primes_[choice]);
            last_move_[choice] = step;
        }
        return holes_.empty();
    }

    const std::vector<int>& residues() const { return residues_; }

private:
    // owners_[i] is the XOR of all indices covering i. At multiplicity one it
    // identifies the sole owner, whose number of uniquely covered sites changes.
    void add(int j, int residue) {
        for (int i = residue; i < static_cast<int>(count_.size()); i += primes_[j]) {
            if (count_[i] == 0) {
                const int last = holes_.back();
                holes_[hole_index_[i]] = last;
                hole_index_[last] = hole_index_[i];
                holes_.pop_back();
                ++unique_[j];
            } else if (count_[i] == 1) {
                --unique_[owners_[i]];
            }
            ++count_[i];
            owners_[i] ^= j;
        }
        residues_[j] = residue;
    }

    void remove(int j) {
        for (int i = residues_[j]; i < static_cast<int>(count_.size()); i += primes_[j]) {
            --count_[i];
            owners_[i] ^= j;
            if (count_[i] == 0) {
                --unique_[j];
                hole_index_[i] = static_cast<int>(holes_.size());
                holes_.push_back(i);
            } else if (count_[i] == 1) {
                ++unique_[owners_[i]];
            }
        }
    }

    const std::vector<int>& primes_;
    std::vector<int> residues_, count_, owners_, unique_, last_move_, holes_, hole_index_;
    std::mt19937 rng_;
};

int main() {
    int n, gap, epochs;
    std::uint32_t seed;
    if (!(std::cin >> n >> gap >> seed >> epochs) || n < 2 || n > 10000 ||
        gap < 2 || gap % 2 || epochs < 0 || gap > 1000000 || epochs > 100000) return 2;
    std::vector<int> primes(n - 1), residues(n - 1);
    for (int j = 0; j < n - 1; ++j) {
        if (!(std::cin >> primes[j] >> residues[j]) || primes[j] < 3 || primes[j] > 1000000 ||
            residues[j] < 0 || residues[j] >= primes[j]) return 2;
    }
    std::mt19937 rng(seed);
    for (int epoch = 0; epoch < epochs; ++epoch) {
        const int extra = 1 + static_cast<int>(rng() % 3);
        const int shift = static_cast<int>(rng() % (extra + 9)) - 4;
        Cover trial(primes, residues, gap / 2 - 1 + extra, shift, rng());
        if (trial.repair(20000)) {
            gap += 2 * extra;
            residues = trial.residues();
        }
    }
    std::cout << gap << '\n';
    for (int residue : residues) std::cout << residue << '\n';
}
