# COM2043 Project 2 - Object-Oriented Expression & Rule Evaluation System (C++17)

## Build & Run
```bash
g++ -std=c++17 -Wall -Wextra -o main main.cpp
./main input.txt
./main test_nested.txt
./main test_errors.txt
```

## Project Structure
| File | Description |
|---|---|
| `Context.h` | Encapsulated variable bindings per record (`set`/`get`/`has`; throws on undefined variable) |
| `Expr.h` | `DivisionByZeroError`, `Value` (`NUMBER`/`BOOL`), abstract `Expr` base class, and 11 concrete subclasses (Composite hierarchy) |
| `Parser.h` | `Rule`, `RuleResult`, helper functions (`trim`, `split`, `is_valid_name`, `parse_number`), prefix `ExprParser`, and `[RULES]`/`[RECORDS]` file loader |
| `main.cpp` | Loads rules and records, evaluates every rule against every record, and prints the summary |

## Design Summary
- **Composite Pattern**: `Expr` -> `NumberLiteral`, `BoolLiteral`, `VariableExpr` (leaves); `BinaryExpr` -> `ArithmeticExpr` (`AddExpr`, `SubExpr`, `MulExpr`, `DivExpr`), `CompareExpr`, `AndExpr`, `OrExpr`; `NotExpr` (unary).
- **Dynamic Dispatch**: `evaluate()`, `to_string()`, `validate()`, and `result_type()` are virtual; no type-tag `if/switch` or `dynamic_cast` branching is used during evaluation.
- **Template Method Pattern**: `BinaryExpr` handles infix formatting and recursive child validation; `ArithmeticExpr` evaluates left-then-right and delegates only `apply(l, r)` to subclasses.
- **Short-Circuit Evaluation**: `AndExpr` and `OrExpr` skip evaluating the right operand when the left operand already determines the result.
- **Static Type Checking**: `validate()` runs at load time to catch type mismatches (e.g., `AND 5 ...`, `+ TRUE 5`, `NOT gpa`); invalid rules are skipped with a `[WARN]` message.
- **Runtime Error Handling**: Undefined variables and division by zero are caught inside `Rule::check()` so evaluation continues without crashing.
- **Optional Action Label**: Rules use `NAME | EXPR | ACTION` (defaults to `NAME` when `ACTION` is omitted).
- **Readability**: Uses straightforward C++ constructs (explicit constructors, plain `if/else` branches, and `while` loops) for easy inspection.

## Test Files
- `input.txt` — Baseline suite (expected output: `expected_output.txt`)
- `test_nested.txt` — Deep nesting and short-circuit suite (expected output: `test_nested_output.txt`)
- `test_errors.txt` — Malformed lines, type mismatches, division by zero, and undefined variables (expected output: `test_errors_output.txt`)
