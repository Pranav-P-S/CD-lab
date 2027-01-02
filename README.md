# Compiler Design Lab

Programs for a compiler design lab course, written in C, Lex and Yacc. They cover finite automata, lexical analysis, parsing and code generation.

## Programs

### Cycle 1: finite automata and lexical analysis

| Folder | What it does |
|---|---|
| [lexical-analyzer](cycle-1/lexical-analyzer) | Splits a source file into keywords, identifiers, numbers, operators and symbols |
| [e-closure](cycle-1/e-closure) | Finds the epsilon closure of every state of an NFA |
| [e-nfa-to-nfa](cycle-1/e-nfa-to-nfa) | Removes the epsilon moves from an NFA |
| [nfa-to-dfa](cycle-1/nfa-to-dfa) | Converts an NFA, with or without epsilon moves, to a DFA by subset construction |
| [minimize-dfa](cycle-1/minimize-dfa) | Minimizes a DFA with the Myhill-Nerode table |

### Cycle 2: Lex and Yacc

| Folder | What it does |
|---|---|
| [valid-substring](cycle-2/valid-substring) | Rejects lines that contain "pran" in any mix of upper and lower case |
| [valid-variable](cycle-2/valid-variable) | Checks for a variable name: a letter followed by letters or digits |
| [for-loop-syntax](cycle-2/for-loop-syntax) | Checks the syntax of a `for` loop with an empty body |
| [calculator](cycle-2/calculator) | Evaluates whole-number expressions with `+ - * /` and brackets |
| [bnf-to-yacc](cycle-2/bnf-to-yacc) | Converts an infix expression to its preorder and postorder forms |

### Cycle 3: parsing

| Folder | What it does |
|---|---|
| [operator-precedence-parser](cycle-3/operator-precedence-parser) | Shift-reduce parser for `E -> E+E \| E*E \| i` that prints every step |
| [first-and-follow](cycle-3/first-and-follow) | Computes the FIRST and FOLLOW sets of a grammar |
| [recursive-descent-parser](cycle-3/recursive-descent-parser) | Parses expressions with `+`, `*` and brackets, one function per non-terminal |

### Cycle 4: code generation

| Folder | What it does |
|---|---|
| [8086-code-generator](cycle-4/8086-code-generator) | Turns three-address code into 8086 assembly in MASM syntax |

## Build and run

You need GCC, Flex, Bison and a Bash shell. On Debian or Ubuntu:

```bash
sudo apt-get install gcc flex bison
```

On Windows, use MSYS2 with its `flex`, `bison` and GCC packages.

```bash
bash build.sh                       # build everything into build/
bash build.sh cycle-2/calculator    # build one folder
bash test.sh                        # build, run the samples and check the output
```

Run a program from its folder in `build/`, because some of them read a file from the current folder:

```bash
cd build/cycle-1/lexical-analyzer
./lexical_analyzer
```

## Samples

Every folder has sample input (`.in`, what you type) and the output of a real run (`.out`). Names such as `calculator.in` belong to the program `calculator`. An extra word marks another case, as in `valid_variable.digit.in`. Files that a program should write are in `expected/`.

Calculator:

```
2+3*4
= 14
(2+3)*4
= 20
7/0
Error: Division by zero
```

Operator precedence parser with the input `i+i*i`:

```
STACK	INPUT	ACTION
$	i+i*i$
$i	+i*i$	SHIFT
$E	+i*i$	REDUCE E->i
$E+	i*i$	SHIFT
$E+i	*i$	SHIFT
$E+E	*i$	REDUCE E->i
$E+E*	i$	SHIFT
$E+E*i	$	SHIFT
$E+E*E	$	REDUCE E->i
$E+E	$	REDUCE E->E*E
$E	$	REDUCE E->E+E

String is Accepted.
```

FIRST and FOLLOW for `E=TR`, `R=+TR`, `R=#`, `T=FY`, `Y=*FY`, `Y=#`, `F=(E)` and `F=i`:

```
FIRST Sets:
FIRST(E) = { ( i }
FIRST(R) = { # + }
FIRST(T) = { ( i }
FIRST(Y) = { # * }
FIRST(F) = { ( i }

FOLLOW Sets:
FOLLOW(E) = { $ ) }
FOLLOW(R) = { $ ) }
FOLLOW(T) = { $ ) + }
FOLLOW(Y) = { $ ) + }
FOLLOW(F) = { $ ) * + }
```

## Input rules and limits

- In the automata programs, `e` is the epsilon symbol. `e-closure` numbers states from 1, and the other two NFA programs number them from 0.
- `minimize-dfa` needs a transition for every state and symbol. It does not ask for a start state, so leave out unreachable states yourself.
- In `first-and-follow`, non-terminals are single upper case letters, `#` is epsilon and `$` marks the end of the input. Write one alternative per line.
- `for-loop-syntax` accepts single names or numbers on each side, so `i = i + 1` is not supported.
- Each line of `input_tac.txt` for the 8086 generator is `operator operand1 operand2 result`, for example `+ a b t1`. An assignment ignores the second operand: `= t4 - x`.

## Credits

Most of the original programs in cycles 1 and 2 were written by Roshin Jimmy ([roshinjimmy](https://github.com/roshinjimmy)).
