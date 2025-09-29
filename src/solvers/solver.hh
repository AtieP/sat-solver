#pragma once


#include "../cnf.hh"


namespace SAT {

    enum LiteralValue {
        UNDEFINED = -1,
        FALSE = 0,
        TRUE = 1
    };

    // The key can only be a positive literal
    using TruthAssignment = std::vector<LiteralValue>;

    bool TestTruthAssignment(const Formula& formula, const TruthAssignment& truthAssignment);
    inline bool IsLiteralTrue(const TruthAssignment& truthAssignment, const Literal& literal) {
        return (literal > 0) ? truthAssignment[abs(literal)] == TRUE : truthAssignment[abs(literal)] == FALSE; 
    }
    inline bool IsLiteralFalse(const TruthAssignment& truthAssignment, const Literal& literal) {
        return (literal > 0) ? truthAssignment[abs(literal)] == FALSE : truthAssignment[abs(literal)] == TRUE; 
    }
    inline bool isLiteralUndefined(const TruthAssignment& truthAssignment, const Literal& literal) {
        return truthAssignment[abs(literal)] == UNDEFINED;
    }
    inline void SetLiteralTrue(TruthAssignment& truthAssignment, const Literal& literal) {
        truthAssignment[abs(literal)] = (literal > 0) ? TRUE : FALSE;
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