#include "solver.hh"


#include <algorithm>
#include <iostream>
#include <cassert>


using namespace SAT;


TestResult
SAT::TestTruthAssignment(const Formula& formula, const TruthAssignment& truthAssignment)
{
    const auto &clauses = formula.clauses;

    for (const auto &clause : clauses) {
        const Literals& literals = clause.literals;

        assert(literals.size() != 0);

        // If we have a clause with only undefined literals, we cannot decide yet whether the formula
        // evaluates to true or false
        bool allAreUndefined = std::all_of(literals.cbegin(), literals.cend(), [&] (const Literal& literal) {
            return IsLiteralUndefined(truthAssignment, literal);
        });

        if (allAreUndefined) {
            return TestResult::UNDEFINED;
        }

        bool clauseSatisfied = std::any_of(literals.cbegin(), literals.cend(), [&] (const Literal& literal) {
            return IsLiteralTrue(truthAssignment, literal);
        });

        if (!clauseSatisfied) {
            return TestResult::FALSE;
        }
    }

    return TestResult::TRUE;
}