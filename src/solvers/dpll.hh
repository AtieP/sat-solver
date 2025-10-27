#pragma once


#include "solver.hh"


namespace SAT {
    class DPLLSolver : public Solver {
        public:
            using Solver::Solver;
            bool solve() override;
    };
}