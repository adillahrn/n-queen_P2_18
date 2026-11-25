// Optimized solver for Preplaced N-Queens using Backtracking + Bitmask.
//
// Key insight: preplaced queens threaten rows ABOVE and BELOW them, but the
// standard bitmask approach only propagates downward. So we precompute a
// per-row "blocked" mask from ALL preplaced queens (column + both diagonals),
// and only propagate diag1/diag2 for free queens placed during backtracking.
//
// Optimizations: fixed C-array, reserve, std::move return.
#include <vector>
#include <string>
#include <utility>
#include <cstdlib>

#include "nqueens.h"

namespace {

int n_;
int queens_[13];
bool rowFixed_[13];
int blocked_[13];
std::vector<std::vector<int>> solutions_;

void solve(int row, int cols, int diag1, int diag2) {
    if (row == n_) {
        solutions_.emplace_back(queens_, queens_ + n_);
        return;
    }

    if (rowFixed_[row]) {
        solve(row + 1, cols, diag1 << 1, diag2 >> 1);
        return;
    }

    int available = ((1 << n_) - 1) & ~(cols | diag1 | diag2 | blocked_[row]);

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

std::vector<std::vector<int>> solvePreplaced(int n, const std::vector<std::pair<int, int>>& preplaced) {
    n_ = n;
    solutions_.clear();
    solutions_.reserve(15000);

    for (int i = 0; i < n; ++i) {
        queens_[i] = -1;
        rowFixed_[i] = false;
        blocked_[i] = 0;
    }

    for (const auto& q : preplaced) {
        queens_[q.first] = q.second;
        rowFixed_[q.first] = true;
    }

    // Check validity: no two preplaced queens should conflict
    for (size_t i = 0; i < preplaced.size(); ++i) {
        for (size_t j = i + 1; j < preplaced.size(); ++j) {
            int r1 = preplaced[i].first, c1 = preplaced[i].second;
            int r2 = preplaced[j].first, c2 = preplaced[j].second;
            if (r1 == r2 || c1 == c2 || std::abs(r1 - r2) == std::abs(c1 - c2))
                return solutions_;
        }
    }

    // Precompute blocked[row]: columns attacked by ANY preplaced queen
    for (const auto& q : preplaced) {
        int pr = q.first, pc = q.second;
        for (int row = 0; row < n; ++row) {
            if (rowFixed_[row]) continue;
            blocked_[row] |= (1 << pc);                          // column
            int c1 = pr + pc - row;                               // "/" diagonal
            if (c1 >= 0 && c1 < n) blocked_[row] |= (1 << c1);
            int c2 = row - pr + pc;                               // "\" diagonal
            if (c2 >= 0 && c2 < n) blocked_[row] |= (1 << c2);
        }
    }

    int fixedCols = 0;
    for (const auto& q : preplaced)
        fixedCols |= (1 << q.second);

    solve(0, fixedCols, 0, 0);

    return std::move(solutions_);
}
