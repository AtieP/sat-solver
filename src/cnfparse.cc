#include "cnf.hh"
#include <cstring>
#include <iostream>


using namespace SAT;


static std::istream&
operator>>(std::istream& stream, Literal& literal)
{
    int lit;
    if (!(stream >> lit).fail()) {
        literal.literal = lit;
    }

    return stream;
}


static void
ParseHeader(std::istream& stream, int& clauses, int& literals)
{
    char *buf = new char[32];

    if ((stream.getline(buf, 32)).fail()) {
        delete[] buf;
        throw CNFParseError("cnfparse: could not parse header (could not read it)");
    }

    if ((sscanf(buf, "p cnf %d %d", &literals, &clauses)) != 2) {
        delete[] buf;
        throw CNFParseError("cnfparse: could not parse header (invalid format)");
    }

    delete[] buf;
}


static void
ParseClauses(std::istream &stream, int& nClauses, int& nLiterals, int &nMaxLiteralsInClauses, Clauses& clauses)
{
    int nClausesRead = 0, nLiteralsInCurrentClause = 0;
    Clause clause;
    Literal literal;

    nMaxLiteralsInClauses = 0;

    while (!(stream >> literal).fail()) {

        // End of clause
        if (literal == 0) {
            nMaxLiteralsInClauses = nMaxLiteralsInClauses > nLiteralsInCurrentClause ? nMaxLiteralsInClauses : nLiteralsInCurrentClause;
            nLiteralsInCurrentClause = 0;
            nClausesRead++;
            clauses.push_back(clause);
            clause = Clause();
            continue;
        }

        nLiteralsInCurrentClause++;

        if (literal > nLiterals) {
            throw CNFParseError("cnfparse: invalid literal");
        }

        clause.literals.push_back(literal);
    }

    if (stream.bad()) {
        throw CNFParseError("cnfparse: input error");
    }

    if (!stream.eof()) {
        throw CNFParseError("cnfparse: invalid literal");
    }

    if (stream.eof() && nClausesRead != nClauses) {
        throw CNFParseError("cnfparse: incorrect amount of clauses read");
    }
}


Formula
SAT::CNFParse(std::istream& stream)
{
    int nClauses, nLiterals, nMaxLiteralsInClauses;
    Clauses clauses;

    ParseHeader(stream, nClauses, nLiterals);
    ParseClauses(stream, nClauses, nLiterals, nMaxLiteralsInClauses, clauses);

    return Formula(clauses, nLiterals, nMaxLiteralsInClauses);
}