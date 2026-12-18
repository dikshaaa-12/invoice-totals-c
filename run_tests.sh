#!/bin/bash
# Compiles invoice.c, runs the 3 validation tests, and saves REAL results:
#   sample-output.txt, evidence/T01-T03.txt, evidence/environment.txt,
#   validation-results.csv
set -u
mkdir -p evidence

echo "Compiling..."
gcc -Wall -Wextra -o invoice invoice.c || { echo "Compile failed"; exit 1; }

{ gcc --version | head -1; uname -srm; date; } > evidence/environment.txt

./invoice practice-data.csv > sample-output.txt

echo "test_id,test_case,expected,observed,pass_fail,evidence" > validation-results.csv

run_test() {  # id, case, input, expected_exit, expected_text, expected_desc
  local id="$1" case_name="$2" input="$3" exp_exit="$4" exp_text="$5" exp_desc="$6"
  local out code status obs
  out=$(./invoice "$input" 2>&1); code=$?
  { echo "Command: ./invoice $input"; echo "----- output -----"; echo "$out"
    echo "----- exit code: $code -----"; } > "evidence/$id.txt"
  status="FAIL"
  if [ "$code" -eq "$exp_exit" ] && echo "$out" | grep -q "$exp_text"; then status="PASS"; fi
  obs=$(echo "$out" | grep -E 'GRAND TOTAL|Rejected|ERROR' | tr '\n' ';')
  echo "$id,$case_name,\"$exp_desc\",\"exit code $code; $obs\",$status,evidence/$id.txt" >> validation-results.csv
  echo "$id: $status (exit code $code)"
}

run_test T01 "Normal input" practice-data.csv 0 "GRAND TOTAL: 38710 cents" \
  "Exit code 0; GRAND TOTAL 38710 cents (\$387.10)"
run_test T02 "Missing or empty input" tests/empty.csv 1 "file is empty" \
  "Exit code 1; error message: file is empty"
run_test T03 "Constraint violation" tests/bad.csv 2 "GRAND TOTAL: 200 cents" \
  "Exit code 2; 2 rows rejected; GRAND TOTAL 200 cents from the one valid row"

echo
echo "Done. See validation-results.csv, sample-output.txt and the evidence folder."
