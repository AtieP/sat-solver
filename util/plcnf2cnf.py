# Usage:
#
# $ swipl
# ?- consult(util/formula2cnf)
# true.
#
# ?- cnf_transform(a => b /\ c \/ ~d, X).
# X = (~a\/b\/ ~d)/\(~a\/c\/ ~d).
#
# ?- halt.
# $ python util/plcnf2cnf.py '(~a\/b\/ ~d)/\(~a\/c\/ ~d).'
# p cnf 6 2
# -1 2 -3 0
# -1 4 -5 0
# echo 'p cnf 6 2
# -1 2 -3 0
# -1 4 -5 0
# ' | ./build/sat /dev/stdin
#

from sys import argv


def main():
    s = argv[1]

    # List of all the lines that will be written out in the file
    out = []

    # Map mapping propositions to literals
    literalMap = {}

    i = 1
    
    disjunctions = s.split("/\\")

    for disjunction in disjunctions:
        literals = disjunction.split("\\/")
        line = []

        for lit in literals:
            literal = lit.strip().replace('(', '').replace(')', '')
            negated = literal[0] == '~'

            if negated:
                literal = literal[1:]

            if not literal in literalMap:
                literalMap[literal] = i
                i += 1

            line.append(str(literalMap[literal] if not negated else -literalMap[literal]))

        line.append('0')

        outLine = " ".join(line)
        out.append(outLine)

    header = f"p cnf {i} {len(out)}"
    print(header + '\n' + '\n'.join(out))
            


if __name__ == "__main__":
    main()