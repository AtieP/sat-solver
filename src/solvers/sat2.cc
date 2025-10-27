
// Specialized SAT-2 solver
// This algorithm works the following way:
// 1. Pick a variable x_i or ~x_i
// 2. Perform resolution, simplify, do unit propagation with next variable
// 3. Repeat step 2 until we are done, or repeat step 1 with a new variable 


#include <algorithm>
#include <iostream>


#include "../cnf.hh"
#include "solver.hh"
#include "sat2.hh"


using namespace SAT;


// Given a truth assignment, simplify a formula and return
// a unit literal
// XXX: formula clauses do not contain duplicates, right?
static Literal
SimplifyFormula(Formula& formula, TruthAssignment& assignment)
{
    Literal literalCandidate(0);
    Clauses& clauses = formula.clauses;

    // Delete clauses which contain a literal that evaluates to true
    clauses.erase(
        std::remove_if(clauses.begin(), clauses.end(), [&] (const Clause& clause) {
            return std::any_of(clause.literals.begin(), clause.literals.end(), [&] (const Literal& literal) {
                return IsLiteralTrue(assignment, literal);
            });
        }),
        clauses.end()
    );

    // Delete from clauses false literals
    for (auto& clause : clauses) {
        // If there is a single false literal there, not valid (Already falsifies whole formula)
        if (clause.literals.size() == 1) {
            const Literal& literal = clause.literals[0];
            if (IsLiteralFalse(assignment, literal)) {
                return 0;   // No more what to simplify
            }
        }

        clause.literals.erase(
            std::remove_if(clause.literals.begin(), clause.literals.end(), [&] (const Literal& literal) {
                return IsLiteralFalse(assignment, literal);
            }),
            clause.literals.end()
        );
    }

    // Delete empty clauses
    clauses.erase(
        std::remove_if(clauses.begin(), clauses.end(), [&] (const Clause &clause) {
            return clause.literals.size() == 0;
        }),
        clauses.end()
    );

    // Pick a unit clause
    auto it = std::find_if(clauses.begin(), clauses.end(), [&] (const Clause &clause) {
        if (clause.literals.size() == 1) {
            const Literal& literal = clause.literals[0];
            if (IsLiteralUndefined(assignment, literal)) {
                return true;
            }
        }
    
        return false;
    });

    if (it != clauses.end()) {
        literalCandidate = it->literals[0];
    } else {
        // Pick any undefined literal
        for (const auto& clause : clauses) {
            auto it = std::find_if(clause.literals.begin(), clause.literals.end(), [&] (const Literal &literal) {
                return IsLiteralUndefined(assignment, literal);
            });
            
            if (it != clause.literals.end()) {
                literalCandidate = *it;
            }
        }
    }

    return literalCandidate;
}



bool
SAT2Solver::solve()
{

    TruthAssignment truthAssignment;
    truthAssignment.resize(formula.nLiterals + 1);

    for (int i = -(formula.nLiterals); i <= formula.nLiterals; i++) {
        if (i == 0) {
            continue;
        }

        // Variable i is the current literal, assumed to be true
        const Clauses& formulaClauses = formula.clauses;

        // Construct new simplified formula with this new assumption
        Formula newFormula(formula.clauses, formula.nLiterals, formula.nMaxLiteralsInClauses);
        std::fill(truthAssignment.begin(), truthAssignment.end(), UNDEFINED); 
        
        Literal literal = i;
        SetLiteralTrue(truthAssignment, literal);

        // Search stops when we cannot simplify any further
        while ((literal = SimplifyFormula(newFormula, truthAssignment))) {
            SetLiteralTrue(truthAssignment, literal);
        }

        if (TestTruthAssignment(formula, truthAssignment) == TestResult::TRUE) {
            return true;
        }
    }

    return false;
}
