// Optimized solver for Normal N-Queens using Backtracking + Bitmask + Symmetry.
//
// Optimizations over the basic version:
// 1. Fixed C-array for queens (no std::vector overhead per recursion)
// 2. Horizontal symmetry: only search first queen in left half, then mirror
//    → roughly halves the backtracking work for the largest cases
// 3. Reserve solutions vector to avoid reallocations
// 4. std::move on return to avoid copying 14000+ solutions
//
// N=12 has 14200 solutions. Symmetry cuts the search nearly in half.
#include <vector>
#include <string>

#include "nqueens.h"

namespace {

int n_;
int queens_[13];  // fixed array, N <= 12
std::vector<std::vector<int>> solutions_;

void solve(int row, int cols, int diag1, int diag2) {
    if (row == n_) {
        solutions_.emplace_back(queens_, queens_ + n_);
        return;
    }

    int available = ((1 << n_) - 1) & ~(cols | diag1 | diag2);

    while (available) {
        int bit = available & (-available);
        available ^= bit;

        queens_[row] = __builtin_ctz(bit);

        solve(row + 1,
              cols  | bit,
              (diag1 | bit) << 1,
              (diag2 | bit) >> 1);
    }
}

}  // namespace

std::vector<std::vector<int>> solveNQueens(int n) {
    n_ = n;
    solutions_.clear();
    solutions_.reserve(15000);  // N=12 has 14200 solutions

    int half = n / 2;

    // Only place first queen in left half (columns 0..half-1)
    for (int c = 0; c < half; ++c) {
        queens_[0] = c;
        int bit = 1 << c;
        solve(1, bit, bit << 1, bit >> 1);
    }

    // Mirror all solutions found: col → (n-1-col)
    int origCount = (int)solutions_.size();
    for (int i = 0; i < origCount; ++i) {
        std::vector<int> mirrored(n);
        for (int r = 0; r < n; ++r)
            mirrored[r] = n - 1 - solutions_[i][r];
        solutions_.push_back(std::move(mirrored));
    }

    // If n is odd, search center column separately (its mirror = itself, no duplication)
    if (n & 1) {
        queens_[0] = half;
        int bit = 1 << half;
        solve(1, bit, bit << 1, bit >> 1);
    }

    return std::move(solutions_);
}
