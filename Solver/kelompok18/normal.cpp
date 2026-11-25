// Solver for Normal N-Queens using Backtracking with Bitmask optimization.
// Algorithm: Recursive backtracking, row by row. Three bitmasks track which
// columns and diagonals are already occupied, giving O(1) conflict checks.
//
// Complexity: O(N!) worst case, but heavy pruning makes it much faster in practice.
// Space: O(N * S) where S is the number of solutions stored.
#include <vector>
#include <string>

#include "nqueens.h"

namespace {

int n_;
std::vector<std::vector<int>> solutions_;
std::vector<int> queens_;  // queens_[row] = column

void solve(int row, int cols, int diag1, int diag2) {
    if (row == n_) {
        solutions_.push_back(queens_);
        return;
    }

    // available = bits representing safe columns for this row
    // cols:  columns already taken
    // diag1: "/" diagonals already taken (row + col)
    // diag2: "\" diagonals already taken (row - col + n - 1)
    int available = ((1 << n_) - 1) & ~(cols | diag1 | diag2);

    while (available) {
        int bit = available & (-available);  // lowest set bit = next column to try
        available &= available - 1;          // clear that bit

        int col = __builtin_ctz(bit);        // count trailing zeros = column index
        queens_[row] = col;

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
    queens_.assign(n, 0);

    solve(0, 0, 0, 0);

    return solutions_;
}
