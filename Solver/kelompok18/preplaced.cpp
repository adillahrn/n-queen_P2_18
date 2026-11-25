// Solver for Preplaced N-Queens using Backtracking with Bitmask optimization.
// Algorithm: First lock the preplaced queens, then backtrack through remaining
// rows using bitmask conflict detection identical to the Normal solver.
//
// Complexity: O((N-P)!) worst case, pruned by bitmask conflict detection.
#include <vector>
#include <string>
#include <utility>

#include "nqueens.h"

namespace {

int n_;
std::vector<std::vector<int>> solutions_;
std::vector<int> queens_;    // queens_[row] = column (-1 if not yet placed)
std::vector<bool> rowFixed_; // true if this row has a preplaced queen
int fixedCols_;              // bitmask of columns used by preplaced queens

void solve(int row, int cols, int diag1, int diag2) {
    if (row == n_) {
        solutions_.push_back(queens_);
        return;
    }

    if (rowFixed_[row]) {
        // This row has a preplaced queen — just propagate its constraints
        int bit = 1 << queens_[row];
        solve(row + 1,
              cols,                    // cols unchanged (already includes this col)
              (diag1 | bit) << 1,      // shift diag1 for next row
              (diag2 | bit) >> 1);     // shift diag2 for next row
        return;
    }

    // Free row: try all available columns
    int available = ((1 << n_) - 1) & ~(cols | diag1 | diag2);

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

std::vector<std::vector<int>> solvePreplaced(int n, const std::vector<std::pair<int, int>>& preplaced) {
    n_ = n;
    solutions_.clear();
    queens_.assign(n, -1);
    rowFixed_.assign(n, false);
    fixedCols_ = 0;

    for (const auto& q : preplaced) {
        queens_[q.first] = q.second;
        rowFixed_[q.first] = true;
        fixedCols_ |= (1 << q.second);
    }

    // Check validity: no two preplaced queens should conflict
    for (size_t i = 0; i < preplaced.size(); ++i) {
        for (size_t j = i + 1; j < preplaced.size(); ++j) {
            int r1 = preplaced[i].first, c1 = preplaced[i].second;
            int r2 = preplaced[j].first, c2 = preplaced[j].second;
            if (r1 == r2 || c1 == c2 || std::abs(r1 - r2) == std::abs(c1 - c2)) {
                return solutions_;  // conflicting preplaced queens → no solution
            }
        }
    }

    // Build initial bitmasks by processing rows 0..(n-1) for preplaced queens
    // The diag bitmasks need to reflect the diagonal threats at row 0.
    // A preplaced queen at (r, c) affects:
    //   diag1 at row 0: bit position (c - r)  (if non-negative)
    //   diag2 at row 0: bit position (c + r)  (if < 2*n)
    int cols = fixedCols_;
    int diag1 = 0, diag2 = 0;

    for (const auto& q : preplaced) {
        int r = q.first, c = q.second;
        int d1 = c - r;
        int d2 = c + r;
        if (d1 >= 0 && d1 < 32) diag1 |= (1 << d1);
        if (d2 >= 0 && d2 < 32) diag2 |= (1 << d2);
    }

    solve(0, cols, diag1, diag2);

    return solutions_;
}
