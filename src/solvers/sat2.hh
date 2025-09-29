#pragma once

#include "solver.hh"


namespace SAT {
    class SAT2Solver : public Solver {
        public:
        using Solver::Solver;
        bool solve() override;
    };
}