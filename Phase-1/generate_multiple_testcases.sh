#!/bin/bash

# Script to generate multiple testcases
# Usage: bash generate_multiple_testcases.sh [num_testcases]
# Example: bash generate_multiple_testcases.sh 5  (generates testcases 1-5)

NUM_TESTCASES=${1:-1}
CONFIG_FILE="../config.json"

echo "============================================================================="
echo "Phase-1: Generating Multiple Test Cases"
echo "============================================================================="
echo "Number of test cases to generate: $NUM_TESTCASES"
echo ""

# Check if config.json exists
if [ ! -f "$CONFIG_FILE" ]; then
    echo "✗ config.json not found at $CONFIG_FILE"
    echo "Creating default config.json..."
    cat > "$CONFIG_FILE" << 'EOF'
{
  "phase1": {
    "num_testcases": 1,
    "num_queries": 20,
    "testcase_id": 1,
    "place_name": "The Loop, Chicago, Illinois, USA",
    "distance_meters": 1000,
    "network_type": "all"
  }
}
EOF
fi

# Generate each testcase
for i in $(seq 1 $NUM_TESTCASES); do
    echo "---"
    echo "Generating Test Case $i..."

    # Update config.json with current testcase_id
    python3 << PYTHON_EOF
import json

with open("$CONFIG_FILE", 'r') as f:
    config = json.load(f)

config['phase1']['testcase_id'] = $i
config['phase1']['num_testcases'] = $NUM_TESTCASES

with open("$CONFIG_FILE", 'w') as f:
    json.dump(config, f, indent=2)
PYTHON_EOF

    # Run generator
    python3 generator.py

    if [ $? -eq 0 ]; then
        echo "✓ Test Case $i generated successfully"
    else
        echo "✗ Failed to generate Test Case $i"
        exit 1
    fi
    echo ""
done

echo "============================================================================="
echo "✅ All test cases generated successfully!"
echo "============================================================================="
echo ""
echo "Generated files:"
for i in $(seq 1 $NUM_TESTCASES); do
    echo "  Testcase $i:"
    echo "    - testcases/graphs/graph_$i.json"
    echo "    - testcases/queries/queries_$i.json"
    echo "    - testcases/expected_output/output_$i.json"
done
echo ""
echo "Next steps:"
echo "  1. Build the C++ executable: cd .. && make run1"
echo "  2. Run testcases: cd Phase-1 && bash run_testcases.sh $NUM_TESTCASES"
