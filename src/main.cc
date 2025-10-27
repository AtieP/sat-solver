#include <iostream>
#include <fstream>
#include "cnf.hh"
#include "solvers/solver.hh"
#include "solvers/dpll.hh"
#include "solvers/o2n.hh"
#include "solvers/sat2.hh"


using namespace SAT;


int
main(int argc, char **argv)
{
    if (argc < 2) {
        std::cerr << "expected filename" << std::endl;
        return 1;
    }

    std::ifstream file(argv[1], std::ios::in);
    if (file.fail()) {
        std::cerr << "error opening " << argv[1] << std::endl;
        return 1;
    }

    try {
        SAT::Formula formula = CNFParse(file);
        Solver *solver;

        // if (formula.nMaxLiteralsInClauses == 2) {
        //     std::cout << "Using SAT-2 solver" << std::endl;
        //     solver = new SAT::SAT2Solver(formula);
        // } else 
        {
            std::cerr << "Using default DPLL solver" << std::endl;
            solver = new SAT::DPLLSolver(formula);
        }

        if (solver->solve()) {
            std::cerr << "SUCCESS - Satisfiable" << std::endl;
        } else {
            std::cerr << "FAIL - Not satisfiable" << std::endl;
        }

        delete solver;
    } catch (const CNFParseError &e) {
        std::cerr << e.what() << std::endl;
        return EXIT_FAILURE;
    }


    return EXIT_SUCCESS;
}