// Solver for Walled N-Queens using Backtracking with pruning.
// Algorithm: Cell-by-cell backtracking. For each free cell, try placing a queen
// or leaving it empty. Walls block attacks between queens on the same line.
// Goal: find ALL boards with the MAXIMUM number of queens.
//
// Optimization: upper-bound pruning — if remaining cells can't reach the current
// best count, abandon the branch early.
#include <vector>
#include <string>
#include <utility>
#include <cstdlib>

#include "nqueens.h"

namespace {

using Board = std::vector<std::pair<int, int>>;

int n_;
const std::vector<std::string>* grid_;
Board queens_;
std::vector<Board> best_;
int bestSize_;
int totalFreeCells_;

int sign(int x) { return (x > 0) - (x < 0); }

// Check if placing a queen at (r,c) is attacked by any existing queen.
// Walls block attacks: if there's a 'W' between two queens on the same line,
// they don't attack each other.
bool isAttacked(int r, int c) {
    for (const auto& q : queens_) {
        int qr = q.first, qc = q.second;
        bool sameLine = (qr == r) || (qc == c) ||
                        (std::abs(qr - r) == std::abs(qc - c));
        if (!sameLine) continue;

        // Check if a wall blocks the attack
        int dr = sign(r - qr);
        int dc = sign(c - qc);
        bool blocked = false;
        int cr = qr + dr, cc = qc + dc;
        while (cr != r || cc != c) {
            if ((*grid_)[cr][cc] == 'W') {
                blocked = true;
                break;
            }
            cr += dr;
            cc += dc;
        }
        if (!blocked) return true;
    }
    return false;
}

void solve(int cell, int freeCellsLeft) {
    // Pruning: even if we place queens on ALL remaining free cells,
    // can we beat or match the current best?
    if ((int)queens_.size() + freeCellsLeft < bestSize_) return;

    if (cell == n_ * n_) {
        int sz = (int)queens_.size();
        if (sz > bestSize_) {
            best_.clear();
            bestSize_ = sz;
            best_.push_back(queens_);
        } else if (sz == bestSize_ && sz > 0) {
            best_.push_back(queens_);
        }
        return;
    }

    int r = cell / n_, c = cell % n_;

    // Count how many free cells are left (including this one if free)
    bool isFree = ((*grid_)[r][c] != 'W');
    int nextFree = freeCellsLeft - (isFree ? 1 : 0);

    if (isFree) {
        if (!isAttacked(r, c)) {
            // Choice 1: place a queen here
            queens_.emplace_back(r, c);
            solve(cell + 1, nextFree);
            queens_.pop_back();
        }

        // Choice 2: leave this cell empty
        solve(cell + 1, nextFree);
    } else {
        // Wall cell: skip
        solve(cell + 1, nextFree);
    }
}

}  // namespace

std::vector<std::vector<std::pair<int, int>>> solveWalled(int n, const std::vector<std::string>& grid) {
    n_ = n;
    grid_ = &grid;
    queens_.clear();
    best_.clear();
    bestSize_ = 0;

    // Count free cells for upper-bound pruning
    totalFreeCells_ = 0;
    for (int r = 0; r < n; ++r)
        for (int c = 0; c < n; ++c)
            if (grid[r][c] != 'W') totalFreeCells_++;

    solve(0, totalFreeCells_);

    return best_;
}
