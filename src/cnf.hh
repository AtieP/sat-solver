#pragma once

#include <vector>
#include <map>
#include <istream>
#include <exception>


namespace SAT
{

    class Literal {
    public:
        int literal;
        Literal(int literal_) : literal(literal_) {};
        Literal() {};
        operator int() const {
            return literal;
        }
    };


    using Literals = std::vector<Literal>;


    class Clause {
    public:
        Literals literals;
    };


    using Clauses = std::vector<Clause>;


    class Formula {
    public:
        Clauses clauses;
        int nLiterals, nMaxLiteralsInClauses;
        Formula(const Clauses& clauses_, int nLiterals_, int nMaxLiteralsInClauses_)
            : clauses(clauses_), nLiterals(nLiterals_), nMaxLiteralsInClauses(nMaxLiteralsInClauses_) {}
    };

    class CNFParseError: public std::exception {
        private:
            const char *message;
        public:
            CNFParseError(const char *message_) : message(message_) {};
            virtual const char *what() const noexcept {
                return message;
            }
    };

    Formula CNFParse(std::istream& stream);
}