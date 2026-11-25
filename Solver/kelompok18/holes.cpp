// Optimized solver for Holed N-Queens using Backtracking + Bitmask.
//
// Same as Normal but holes are pre-computed as per-row bitmasks.
// Queens cannot be placed on holes, but attacks pass through them.
//
// Optimizations: fixed C-array, reserve, std::move return.
#include <vector>
#include <string>

#include "nqueens.h"

namespace {

int n_;
int queens_[13];
int holeMask_[13];
std::vector<std::vector<int>> solutions_;

void solve(int row, int cols, int diag1, int diag2) {
    if (row == n_) {
        solutions_.emplace_back(queens_, queens_ + n_);
        return;
    }

    int available = ((1 << n_) - 1) & ~(cols | diag1 | diag2 | holeMask_[row]);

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

std::vector<std::vector<int>> solveHoles(int n, const std::vector<std::string>& grid) {
    n_ = n;
    solutions_.clear();
    solutions_.reserve(15000);

    for (int r = 0; r < n; ++r) {
        int mask = 0;
        for (int c = 0; c < n; ++c)
            if (grid[r][c] == 'H') mask |= (1 << c);
        holeMask_[r] = mask;
    }

    solve(0, 0, 0, 0);

    return std::move(solutions_);
}
