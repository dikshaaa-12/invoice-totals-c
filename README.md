# Invoice Totals in C (Task 1 - Calculate invoice totals)

C Programming Internship (Swynex) - simulated inventory billing CLI project.
**All data in this project is synthetic practice data. No real customer or personal information is used.**

## What it does
`invoice.c` reads item records from a CSV file, calculates each line total
(`quantity x unit_price`) and the invoice grand total using **integer cents only**
(no floating point), and prints the result. Invalid rows are rejected with an error
that names the line number; they are never silently fixed.

## Tools used
- Language: C
- Compiler: gcc  (version: see `evidence/environment.txt`)
- Environment: Linux (Ubuntu 24.04) terminal; gcc 13.3.0 (details in `evidence/environment.txt`)

## Files
| File | Purpose |
|---|---|
| `invoice.c` | The program (source code) |
| `practice-data.csv` | Original supplied input (24 records, unchanged) |
| `sample-output.txt` | Program output for `practice-data.csv` |
| `tests/empty.csv` | Synthetic test input: empty file |
| `tests/bad.csv` | Synthetic test input: negative and non-numeric values |
| `validation-template.csv` | Original blank test template |
| `validation-results.csv` | Completed tests (expected, observed, pass/fail, evidence) |
| `evidence/` | Saved terminal output of each test + environment info |
| `run_tests.sh` | Script that compiles and runs all tests and records results |

## How to build and run
```
gcc -Wall -Wextra -o invoice invoice.c
./invoice practice-data.csv
```
To run everything (sample output + all validation tests):
```
bash run_tests.sh
```

## Workflow (original -> output)
`practice-data.csv` (original, unchanged) -> `invoice` program -> `sample-output.txt`

## Input format
CSV with a header line, then rows of:
`item_id,name,quantity,unit_price,stock`

## Assumptions
- `unit_price` is **already in integer cents** (e.g. 105 = $1.05). No conversion is applied.
- `quantity`, `unit_price` and `stock` must be whole numbers >= 0.
- Every row must have exactly 5 fields.
- Rows that break these rules are rejected and counted; the total only includes valid rows.
- Blank lines are ignored.
- `data-dictionary.csv` was not supplied, so the units above are assumptions.

## How the results were produced
The program was compiled and the tests were run with `bash run_tests.sh` in a Linux terminal.
The files `sample-output.txt`, `validation-results.csv` and everything in `evidence/` are the real,
unedited output of that run. Anyone can reproduce them by running the same script.

## Results
For `practice-data.csv`: **24 valid rows, grand total = 38710 cents ($387.10)**,
which matches an independent calculation.

## Exit codes
| Code | Meaning |
|---|---|
| 0 | All rows valid |
| 1 | File missing, empty, or no valid rows |
| 2 | Some rows rejected (total covers valid rows only) |

## Validation
Three tests are recorded in `validation-results.csv` with saved evidence in `evidence/`:
- **T01** Normal input
- **T02** Missing or empty input
- **T03** Constraint violation (negative quantity, non-numeric value)

## Limitations
- CSV fields containing commas or quotes are not supported.
- Lines longer than 255 characters are not handled.
- `item_id` and `name` are limited to 31 characters.
- No tax, discounts or currency conversion.
- `stock` is only checked to be non-negative; the program does not reject `quantity > stock`.
