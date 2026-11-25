// Solver for Holed N-Queens using Backtracking with Bitmask optimization.
// Algorithm: Same as Normal backtracking with bitmask, but additionally
// mask out hole cells so queens can never be placed on them.
// Attacks pass through holes (holes do NOT block attacks).
//
// Complexity: O(N!) worst case, pruned by bitmask + hole masking.
#include <vector>
#include <string>

#include "nqueens.h"

namespace {

int n_;
std::vector<std::vector<int>> solutions_;
std::vector<int> queens_;
std::vector<int> holeMask_;  // holeMask_[row] = bitmask of holes in that row

void solve(int row, int cols, int diag1, int diag2) {
    if (row == n_) {
        solutions_.push_back(queens_);
        return;
    }

    // available columns = all columns minus (taken cols | taken diags | holes)
    int available = ((1 << n_) - 1) & ~(cols | diag1 | diag2 | holeMask_[row]);

    while (available) {
        int bit = available & (-available);
        available &= available - 1;

        int col = __builtin_ctz(bit);
        queens_[row] = col;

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
    queens_.assign(n, 0);
    holeMask_.assign(n, 0);

    // Build hole bitmask for each row
    for (int r = 0; r < n; ++r) {
        int mask = 0;
        for (int c = 0; c < n; ++c) {
            if (grid[r][c] == 'H') {
                mask |= (1 << c);
            }
        }
        holeMask_[r] = mask;
    }

    solve(0, 0, 0, 0);

    return solutions_;
}
