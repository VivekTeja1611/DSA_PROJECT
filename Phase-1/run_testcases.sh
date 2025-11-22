#!/bin/bash

# Script to run Phase-1 executable for multiple testcases
# Usage: bash run_testcases.sh [num_testcases]
# Example: bash run_testcases.sh 5  (runs testcases 1-5)

NUM_TESTCASES=${1:-1}

echo "============================================================================="
echo "Phase-1: Running Multiple Test Cases"
echo "============================================================================="
echo "Number of test cases to run: $NUM_TESTCASES"
echo ""

# Check if executable exists
if [ ! -f "phase1" ]; then
    echo "✗ Executable 'phase1' not found. Please run 'make run1' first."
    exit 1
fi

# Create generated_output directory
mkdir -p testcases/generated_output

# Loop through each testcase
for i in $(seq 1 $NUM_TESTCASES); do
    GRAPH_FILE="testcases/graphs/graph.json"
    QUERIES_FILE="testcases/queries/queries_$i.json"
    OUTPUT_FILE="testcases/generated_output/output_$i.json"
    EXPECTED_FILE="testcases/expected_output/output_$i.json"

    echo "---"
    echo "Test Case $i:"

    # Check if graph and queries exist
    if [ ! -f "$GRAPH_FILE" ]; then
        echo "  ✗ Graph file not found: $GRAPH_FILE"
        continue
    fi

    if [ ! -f "$QUERIES_FILE" ]; then
        echo "  ✗ Queries file not found: $QUERIES_FILE"
        continue
    fi

    echo "  Running with:"
    echo "    Graph:  $GRAPH_FILE"
    echo "    Queries: $QUERIES_FILE"
    echo "    Output: $OUTPUT_FILE"

    # Run the executable
    ./phase1 "$GRAPH_FILE" "$QUERIES_FILE" "$OUTPUT_FILE"

    # Check if output was generated
    if [ -f "$OUTPUT_FILE" ]; then
        echo "  ✓ Output generated: $OUTPUT_FILE"

        # Compare with expected output if it exists
        if [ -f "$EXPECTED_FILE" ]; then
            echo "  Comparing with expected output..."
            diff -q "$EXPECTED_FILE" "$OUTPUT_FILE" > /dev/null 2>&1
            if [ $? -eq 0 ]; then
                echo "  ✓ Output matches expected output!"
            else
                echo "  ⚠ Output differs from expected output"
                echo "    Use: diff $EXPECTED_FILE $OUTPUT_FILE"
            fi
        else
            echo "  ⚠ Expected output not found: $EXPECTED_FILE"
        fi
    else
        echo "  ✗ Failed to generate output"
    fi
    echo ""
done

echo "============================================================================="
echo "✅ All test cases completed!"
echo "============================================================================="
echo ""
echo "Generated outputs saved in: testcases/generated_output/"
echo "Compare with expected outputs in: testcases/expected_output/"
