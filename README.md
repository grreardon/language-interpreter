# Interpreter (In Progress)

A C-like scripting language and its tree-walking interpreter, written from
scratch in C++20 with Flex and Bison. Programs use the `.gg` extension.

```js
func factorial(n) {
    if (n <= 1) {
        return 1;
    }
    return n * factorial(n - 1);
}

func makeCounter() {
    let count = 0;
    func next() { count += 1; return count; }
    return next;
}

let tick = makeCounter();
for (let i = 1; i <= 5; i += 1) {
    print(tick(), factorial(i));
}
```

Grammar in [`Grammar.txt`](Grammar.txt).

## State

Working:

- Variables with block scoping (`let`, assignment, `+=` and friends)
- Full C-style operator precedence, including `**`, bitwise and shift operators
- `if` / `else if` / `else`, `while`, `for`, `break`, `continue`
- Functions as values, recursion, nested functions and closures
- Short-circuiting `&&` and `||`
- Runtime errors with a message and a non-zero exit code
- One built-in: `print`, which takes any number of arguments

Not done yet:

- Arrays. They parse (`[1, 2, 3]`, `arr[0]`, `arr[0] = 1`) but fail at runtime.
- Member access (`a.b`). It parses but has no runtime meaning.
- Line numbers in runtime errors.

## Language notes

There is one number type, a 64-bit float. Bitwise operators require whole
numbers and throw on anything else.

Arguments are passed by value. Functions see the scope they were defined in,
not the scope they were called from.

Conditions accept any value:

| Value | Truthy |
|---|---|
| `false`, `0`, `""`, nil | no |
| everything else | yes |

A function that ends without `return` gives nil. Calls nested more than 1000
deep stop with a stack overflow error.

## Build

Bison 3.6+, Flex, and a C++20 compiler. macOS ships Bison 2.3, which is too old:

```bash
brew install bison
export PATH="$(brew --prefix bison)/bin:$PATH"
```

```bash
bison -d -v parser.y
flex lexer.l
clang++ -std=c++20 -x c++ -o interpreter \
    parser.tab.c lex.yy.c \
    AST/Expr/Expr.cpp AST/Stmt/Statement.cpp \
    AST/Value/Value.cpp \
    Runtime/Helpers/CheckTruthy.cpp \
    Runtime/Environment/Environment.cpp \
    Runtime/Interpreter/Interpreter.cpp
```

## Run

The interpreter reads a program from standard input:

```console
$ ./interpreter < tests/programs/primes.gg
$ echo 'print(1 + 2 * 3);' | ./interpreter
7
```

## Tests

```bash
tests/run.sh
```

Each `.gg` file in `tests/programs/` and `tests/errors/` has a matching
`.expected` file. The script runs every program and compares its output,
standard output and standard error together, against that file.

`tests/overall.gg`, `tests/edge_cases.gg` and `tests/failures.txt` are older
parser tests. They are not run by the script.

## AI use

The interpreter is not AI generated. The test suite in `tests/programs/`,
`tests/errors/` and `tests/run.sh` is.
