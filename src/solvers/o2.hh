#pragma once


#include "solver.hh"


namespace SAT {

    class O2Solver : public Solver {
        public:

        // inherit constructor
        using Solver::Solver;
        bool solve() override;
    };

}
