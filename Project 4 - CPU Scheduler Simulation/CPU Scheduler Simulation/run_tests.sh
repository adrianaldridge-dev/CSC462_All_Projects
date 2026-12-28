#!/bin/bash

# Compile the project first
make clean && make

if [ ! -f ./simulator ]; then
    echo "Error: Simulator failed to compile."
    exit 1
fi

RUN_TESTS() {
    local test_dir=$1
    local type_name=$2
    local failed=0
    local passed=0

    echo "----------------------------------------"
    echo "Running $type_name Test Cases..."
    echo "----------------------------------------"

    for infile in "$test_dir"/*.in; do
        base="${infile%.in}"
        outfile="${base}.out"
        test_name=$(basename "$base")

        # Run simulator with input file and capture output to a temp file
        ./simulator "$infile" > temp_actual.out

        # Compare output using diff
        diff -u "$outfile" temp_actual.out > temp_diff.patch

        if [ $? -eq 0 ]; then
            echo "[PASS] $test_name"
            passed=$((passed + 1))
        else
            echo "[FAIL] $test_name mismatch:"
            cat temp_diff.patch
            failed=$((failed + 1))
        fi
    done

    echo "Results for $type_name: Passed=$passed, Failed=$failed"
    echo ""
}

# Run public tests (packaged with students)
RUN_TESTS "tests/public" "Public"

# Run private tests (used for grading)
if [ -d "tests/private" ]; then
    RUN_TESTS "tests/private" "Private"
fi

# Cleanup temp files
rm -f temp_actual.out temp_diff.patch
