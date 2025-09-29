#include "solver.hh"


using namespace SAT;


bool
SAT::TestTruthAssignment(const Formula& formula, const TruthAssignment& truthAssignment)
{
    const auto &clauses = formula.clauses;

    for (const auto &clause : clauses) {
        bool clauseSatisfied = false;
        for (const auto& literal : clause.literals) {
            // If the literal is:
            // P -> literal must be TRUE in the map
            // ~P -> literal must be FALSE in the map
            if (IsLiteralTrue(truthAssignment, literal))
                clauseSatisfied = true;

            if (clauseSatisfied)
                break;
        }

        if (!clauseSatisfied)
            return false;
    }

    return true;
}