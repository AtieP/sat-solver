#pragma once


#include "../cnf.hh"
#include <cassert>


namespace SAT {

    enum LiteralValue {
        UNDEFINED = -1,
        FALSE = 0,
        TRUE = 1
    };

    enum class TestResult {
        UNDEFINED,      // There is a clause with all undefined truth assignments
        FALSE,          // Formula evaluates to false
        TRUE            // Formula evaluates to true
    };

    // The key can only be a positive literal
    using TruthAssignment = std::vector<LiteralValue>;

    TestResult TestTruthAssignment(const Formula& formula, const TruthAssignment& truthAssignment);

    inline Literal AbsLiteral(const Literal& literal) {
        return Literal(abs(literal));
    }

    inline bool NegatedLiteral(const Literal& literal) {
        return literal < 0;
    }

    inline Literal NegateLiteral(const Literal& literal) {
        return -literal;
    }

    inline bool IsLiteralTrue(const TruthAssignment& truthAssignment, const Literal& literal) {
        return !NegatedLiteral(literal) ? (truthAssignment[AbsLiteral(literal)] == TRUE) : (truthAssignment[AbsLiteral(literal)] == FALSE); 
    }

    inline bool IsLiteralFalse(const TruthAssignment& truthAssignment, const Literal& literal) {
        return !NegatedLiteral(literal) ? (truthAssignment[AbsLiteral(literal)] == FALSE) : (truthAssignment[AbsLiteral(literal)] == TRUE); 
    }

    inline bool IsLiteralUndefined(const TruthAssignment& truthAssignment, const Literal& literal) {
        return truthAssignment[AbsLiteral(literal)] == UNDEFINED;
    }

    inline void SetLiteralTrue(TruthAssignment& truthAssignment, const Literal& literal) {
        truthAssignment[AbsLiteral(literal)] = !NegatedLiteral(literal) ? TRUE : FALSE;
    }

    inline void SetLiteralFalse(TruthAssignment& truthAssignment, const Literal& literal) {
        truthAssignment[AbsLiteral(literal)] = !NegatedLiteral(literal) ? FALSE : TRUE;
    }

    inline void SetLiteralUndefined(TruthAssignment& truthAssignment, const Literal& literal) {
        truthAssignment[AbsLiteral(literal)] = UNDEFINED;
    }

    class Solver {

        public:
            const Formula& formula;
            Solver(const Formula &formula_) : formula(formula_) {};

            // Returns true if the formula can be satisfies,
            // otherwise, returns false.
            virtual bool solve() = 0;
    };
}