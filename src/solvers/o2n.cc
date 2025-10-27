// The most basic SAT solver
// Iterates over all posibilities. Does no optimizations.

#include "o2n.hh"
#include <vector>


using namespace SAT;


bool
O2nSolver::solve()
{
    TruthAssignment assignment;
    assignment.resize(formula.nLiterals + 1);
    std::fill(assignment.begin(), assignment.end(), FALSE);

    while (true) {
        if (TestTruthAssignment(formula, assignment) == TestResult::TRUE)
            return true;

        // We have to toggle at least one assignment
        bool flipped = false;
        for (auto it = assignment.begin(); it != assignment.end(); it++) {
            if (*it == FALSE) {
                *it = TRUE;
                flipped = true;
                break;
            }

            *it = FALSE;
        }

        // Exhausted
        if (flipped == false) {
            return false;
        }
    }
}
