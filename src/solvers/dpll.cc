// Davis-Putenam-Logemann-Loveland solver


#include <algorithm>
#include <iostream>
#include <stack>
#include <utility>
#include <cassert>

#include "solver.hh"
#include "dpll.hh"


using namespace SAT;


enum class HowAdded {
    TREE_TRAVERSAL,
    UNIT_PROPAGATION_ELIMINATION
};


using LiteralStackElement = std::pair<Literal, HowAdded>;
using LiteralStack = std::stack<LiteralStackElement>;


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
            // Otherwise, check that it is consistent. Otherwise, the whole formula is false
            if (IsLiteralUndefined(truthAssignment, literal)) {
                SetLiteralTrue(truthAssignment, literal);
                if (literalStack) {
                    (*literalStack).push(std::make_pair(literal, HowAdded::UNIT_PROPAGATION_ELIMINATION));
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
            assert(literals.size() != 0);
            return std::any_of(literals.begin(), literals.end(), [&] (const Literal& literal) {
                return IsLiteralTrue(truthAssignment, literal);
            });
        }),
        clauses.end()
    );

    // Remove literals from clauses where they are false
    for (auto& clause : clauses) {
        Literals& literals = clause.literals;

        assert(literals.size() != 0);

        literals.erase(
            std::remove_if(literals.begin(), literals.end(), [&] (const Literal& literal) {
                return IsLiteralFalse(truthAssignment, literal);
            }),
            literals.end()
        );

        if (literals.size() == 0) {
            // We have just eliminated a clause consisting of literals that
            // evaluate to false.
            std::cout << "really bad" << std::endl;
            return false;
        }
    }

    return true;
}


// Returns an unit literal
// Otherwise, returns 0
static Literal
ExistsUnitLiteral(Formula &formula) {
    auto pos = std::find_if(formula.clauses.cbegin(), formula.clauses.cend(), [] (const Clause &clause) { assert(clause.literals.size() != 0); return clause.literals.size() == 1; });
    return (pos != formula.clauses.cend()) ? ((*pos).literals[0]) : Literal(0);
}


// Returns true if there is no contradiction
static bool
UnitPropagation(Formula& formula, TruthAssignment& truthAssignment, LiteralStack *literalStack)
{
    bool ret;
    while (ExistsUnitLiteral(formula)) {
        if (!SetUnitLiterals(formula, truthAssignment, literalStack))
            return false;

        if (!Conditioning(formula, truthAssignment))
            return false;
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
                (*literalStack).push(std::make_pair(literal, HowAdded::UNIT_PROPAGATION_ELIMINATION));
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
        std::cout << "conditioning 1 out" << std::endl;
        return false;
    }

    if (!UnitPropagation(formula, truthAssignment, literalStack)) {
        std::cout << "unit propagation 1 out" << std::endl;
        return false;
    }

    while (PureLiteralElimination(formula, truthAssignment, literalStack)) {
        if (!Conditioning(formula, truthAssignment)) {
            std::cout << "conditioning 3 out" << std::endl;
            return false;
        }
    }

    if (!Conditioning(formula, truthAssignment)) {
        std::cout << "conditioning 4 out" << std::endl;
        return false;
    }

    return true;
}


static bool
NoClauses(const Formula &formula)
{
    std::cout << "JKDHJDSHSDJKDFSJK " << formula.clauses.size() << std::endl;
    return formula.clauses.size() == 0;
}


static Literal
PickNextLiteral(const Formula &formula, const TruthAssignment &truthAssignment)
{
    const Clauses& clauses = formula.clauses;
    assert(clauses.size() != 0);
    assert(clauses[0].literals.size() != 0);

    // for (int i = formula.nLiterals; i > 0; i--) {
    //     if (IsLiteralUndefined(truthAssignment, Literal(-i)))
    //         return Literal(-i);
    // }

    // assert(!!"reached end of loop");
    
    return clauses[0].literals[0];
}


bool
DPLLSolver::solve()
{
    TruthAssignment masterAssignment;
    Formula masterFormula = formula;

    masterAssignment.resize(formula.nLiterals + 1);
    std::fill(masterAssignment.begin(), masterAssignment.end(), UNDEFINED);

    // Perform unit propagation and pure literal elimination as most as possible at the beginning
    if (!Simplify(masterFormula, masterAssignment, nullptr)) {
        return false;
    }

    if (NoClauses(masterFormula)) {
        return true;
    }

    // Populate stack with the initial choices
    LiteralStack literalStack;
    Literal nextLiteral;

    nextLiteral = PickNextLiteral(masterFormula, masterAssignment);
    literalStack.push(std::make_pair(nextLiteral, HowAdded::TREE_TRAVERSAL));
    literalStack.push(std::make_pair(-nextLiteral, HowAdded::TREE_TRAVERSAL));

    // Start travesing choices that are being created
    Formula currentFormula = masterFormula;
    TruthAssignment &currentAssignment = masterAssignment;

    bool rollingBack = false;
    bool alreadyCopied = false;

    std::cout << "starting traversal" << std::endl;

    TestResult result;
    while (!literalStack.empty()) {
        LiteralStackElement element = literalStack.top();
        literalStack.pop();

        Literal currentLiteral = std::get<Literal>(element);
        HowAdded currentHowAdded = std::get<HowAdded>(element);

        if (rollingBack && !alreadyCopied) {
            currentFormula = masterFormula;
            alreadyCopied = true;
        }

        // If we are rolling back, and we have stumbled on a literal added
        // by using `PickNextLiteral`, reconstruct formula from that point,
        // and continue as normal
        if (currentHowAdded == HowAdded::TREE_TRAVERSAL && rollingBack) {
            std::cout << "---- End rolling back" << std::endl;
            rollingBack = false;
            alreadyCopied = false;
        } else if (currentHowAdded == HowAdded::UNIT_PROPAGATION_ELIMINATION && rollingBack) {
            // Undo literal that has been set by unit propagation/pure elimination
            std::cout << "Eliminating " << currentLiteral << std::endl;
            SetLiteralUndefined(currentAssignment, currentLiteral);
            continue;
        } else {
            assert(!( currentHowAdded == HowAdded::UNIT_PROPAGATION_ELIMINATION && !rollingBack ));
        }

        // Try with the current literal set as true
        std::cout << "Current literal is " << currentLiteral << std::endl;
        SetLiteralTrue(currentAssignment, currentLiteral);
    
        if (!Simplify(currentFormula, currentAssignment, &literalStack)) {
            // While simplifying, we have reached a contradiction, so roll back and pick
            // the another variant
            rollingBack = true;
            alreadyCopied = false;
            std::cout << "---- Start rolling back" << std::endl;
        } else {
            if (NoClauses(currentFormula)) {
                return true;
            }

            nextLiteral = PickNextLiteral(currentFormula, currentAssignment);
            literalStack.push(std::make_pair(-nextLiteral, HowAdded::TREE_TRAVERSAL));
            literalStack.push(std::make_pair(nextLiteral, HowAdded::TREE_TRAVERSAL));
            std::cout << "adding " << nextLiteral << std::endl;
        }
    }

    if (rollingBack && !alreadyCopied) {
        currentFormula = masterFormula;
        alreadyCopied = true;
    }

    TestResult res = TestTruthAssignment(currentFormula, currentAssignment);
    switch (res){
        case TestResult::FALSE:
            std::cout << "F" << std::endl;
            break;
        
        case TestResult::TRUE:
            assert(!!("impossible to stack empty and T"));
        
        default:
            assert(!!("undefined found in test"));
        
    }

    return res == TestResult::TRUE;
}