// Davis-Putenam-Logemann-Loveland solver


#include <algorithm>
#include <stack>
#include <utility>


#include "solver.hh"
#include "dpll.hh"


using namespace SAT;


using LiteralStack = std::stack<Literal>;


// Returns true if there are no contradictions, false otherwise
static bool
SetUnitLiterals(Formula& formula, TruthAssignment& truthAssignment, LiteralStack *literalStack)
{
    Clauses& clauses = formula.clauses;

    // Set literal values of clauses with only one literal that is undefined
    for (const auto& clause : clauses) {
        if (clause.literals.size() == 1) {
            Literal literal = clause.literals[0];

            // If the literal has not been assigned a truth value yet,
            // assign one
            // Otherwise, check that it is consistent. Otherwise, the whole formula would be false
            if (IsLiteralUndefined(truthAssignment, literal)) {
                SetLiteralTrue(truthAssignment, literal);
                if (literalStack) {
                    (*literalStack).push(literal);
                }
            } else {
                if (IsLiteralFalse(truthAssignment, literal)) {
                    return false;
                }
            }
        }
    }

    return true;
}


// Returns true if there is no contradiction
static bool
Conditioning(Formula& formula, TruthAssignment& truthAssignment)
{
    Clauses& clauses = formula.clauses;

    // Remove clauses where there are true literals
    clauses.erase(
        std::remove_if(clauses.begin(), clauses.end(), [&] (const Clause& clause) {
            const Literals& literals = clause.literals;
            return std::any_of(literals.begin(), literals.end(), [&] (const Literal& literal) {
                return IsLiteralTrue(truthAssignment, literal);
            });
        }),
        clauses.end()
    );

    // Remove literals from clauses where they are false
    for (auto& clause : clauses) {
        Literals& literals = clause.literals;
        if (clause.literals.size() == 1) {
            const Literal& literal = clause.literals[0];
            if (IsLiteralFalse(truthAssignment, literal)) {
                return false;   // No more what to simplify
            }
        }

        literals.erase(
            std::remove_if(literals.begin(), literals.end(), [&] (const Literal& literal) {
                return IsLiteralFalse(truthAssignment, literal);
            }),
            literals.end()
        );

        if (literals.size() == 0) {
            // We have just eliminated a clause consisting of literals that
            // evaluate to false.
            return false;
        }
    }
    
    
    return true;
}


// Returns an unit literal
// Otherwise, returns 0
static Literal
ExistsUnitLiteral(Formula &formula) {
    auto pos = std::find_if(formula.clauses.cbegin(), formula.clauses.cend(), [] (const Clause &clause) {
        return clause.literals.size() == 1;
    });
    return (pos != formula.clauses.cend()) ? ((*pos).literals[0]) : Literal(0);
}


// Returns true if there is no contradiction
static bool
UnitPropagation(Formula& formula, TruthAssignment& truthAssignment, LiteralStack *literalStack)
{
    while (ExistsUnitLiteral(formula)) {
        if (!SetUnitLiterals(formula, truthAssignment, literalStack)) {
            return false;
        }

        if (!Conditioning(formula, truthAssignment)) {
            return false;
        }
    }

    return true;
}


// Returns true if pure literals have to be eliminated by conditioning, false otherwise
static bool
PureLiteralElimination(Formula& formula, TruthAssignment& truthAssignment, LiteralStack *literalStack)
{
    bool ret = false;

    for (int i = -(formula.nLiterals); i <= formula.nLiterals; i++) {
        Literal literal{i};

        if (i == 0) {
            continue;
        }

        if (!IsLiteralUndefined(truthAssignment, literal)) {
            continue;
        }

        bool pure = true;
        for (const auto& clause : formula.clauses) {
            const Literals& literals = clause.literals;
            auto pos = std::find(literals.cbegin(), literals.cend(), NegateLiteral(literal));
            if (pos != literals.cend()) {
                pure = false;
                break;
            }
        }

        if (pure) {
            ret = true;
            SetLiteralTrue(truthAssignment, literal);
            if (literalStack) {
                (*literalStack).push(literal);
            }
        }
    }

    return ret;
}


// Return true if no contradictions, false otherwise
static bool
Simplify(Formula &formula, TruthAssignment &truthAssignment, LiteralStack *literalStack)
{
    if (!Conditioning(formula, truthAssignment)) {
        return false;
    }

    if (!UnitPropagation(formula, truthAssignment, literalStack)) {
        return false;
    }

    while (PureLiteralElimination(formula, truthAssignment, literalStack)) {
        if (!Conditioning(formula, truthAssignment)) {
            return false;
        }
    }

    if (!Conditioning(formula, truthAssignment)) {
        return false;
    }

    return true;
}


static bool
NoClauses(const Formula &formula)
{
    return formula.clauses.size() == 0;
}


static Literal
PickNextLiteral(const Formula &formula, const TruthAssignment &truthAssignment)
{
    const Clauses& clauses = formula.clauses;
    return clauses[0].literals[0];
}

bool
DPLLSolver::solve()
{
    TruthAssignment masterAssignment;
    Formula masterFormula = formula;

    masterAssignment.resize(formula.nLiterals + 1);
    std::fill(masterAssignment.begin(), masterAssignment.end(), UNDEFINED);

    TruthAssignment testAssignment;
    testAssignment.resize(formula.nLiterals + 1);
    std::fill(testAssignment.begin(), testAssignment.end(), UNDEFINED);

    // Perform unit propagation and pure literal elimination as most as possible at the beginning
    if (!Simplify(masterFormula, masterAssignment, nullptr)) {
        return false;
    }

    if (NoClauses(masterFormula)) {
        return true;
    }

    // Populate stack with the initial choices
    LiteralStack undoStack;
    Literal undoStackMarker{0};
    Literal literal;

    undoStack.push(undoStackMarker);

    literal = PickNextLiteral(masterFormula, masterAssignment);
    undoStack.push(undoStackMarker);
    undoStack.push(undoStackMarker);

    Formula formula = masterFormula;
    TruthAssignment &assignment = masterAssignment;

    while (!undoStack.empty()) {
        // Try with the current literal set as true
        undoStack.push(literal);
        SetLiteralTrue(assignment, literal);

        if (!Simplify(formula, assignment, &undoStack)) {
            // Current choice falsifies formula: set truth assignments done by conditioning
            // to undefined, and eliminate current choice
            while (undoStack.top() != undoStackMarker) {
                literal = undoStack.top();
                SetLiteralUndefined(assignment, literal);
                undoStack.pop();
            }

            undoStack.pop();

            literal = NegateLiteral(literal);
            formula = masterFormula;
        } else {
            if (NoClauses(formula)) {
                return true;
            }

            literal = PickNextLiteral(formula, assignment);
            undoStack.push(undoStackMarker);
        }
    }

    return false;
}