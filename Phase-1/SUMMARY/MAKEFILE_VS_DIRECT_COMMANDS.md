# Makefile Commands vs Direct Commands

This guide shows the equivalent direct commands for each makefile target.

---

## Overview

The Makefile is just a convenience wrapper. Every command can be run directly without it.

**Makefile Advantages**: Simple syntax, automatic dependency handling
**Direct Commands**: Full control, transparency, scriptable

---

## Complete Workflow

### Using Makefile (Simplest)

```bash
make graph1
make queries1
make run1
make clean
```

### Using Direct Commands (More Transparent)

```bash
# Step 1: Generate Graph
cd Phase-1
python3 generator.py --graph-only
cd ..

# Step 2: Generate Queries
cd Phase-1
python3 generator.py --queries-only
cd ..

# Step 3: Compile
g++ -std=c++17 -Wall -Wextra -g -O2 \
  -I./Phase-1/ -I./Phase-1/src/ -I./Phase-1/src/algorithms/ \
  Phase-1/src/SampleDriver.cpp Phase-1/src/Graph.cpp \
  Phase-1/src/algorithms/algorithms.cpp \
  Phase-1/src/algorithms/knn.cpp \
  Phase-1/src/algorithms/shortest_path.cpp \
  -o phase1

# Step 4: Create output directory
mkdir -p Phase-1/testcases/generated_output

# Step 5: Run
./phase1 Phase-1/testcases/graphs/graph.json \
         Phase-1/testcases/queries/queries_1.json \
         Phase-1/testcases/generated_output/output_1.json

# Step 6: Clean
rm -f phase1
rm -f Phase-1/testcases/*.json Phase-1/testcases/**/*.json
```

---

## Command-by-Command Comparison

### 1. HELP

#### Makefile
```bash
make help
```

#### Direct Command
```bash
echo "No direct equivalent - see Makefile for target list"
cat Makefile | grep "^[a-z]" | head -20
```

---

### 2. GRAPH GENERATION (Phase-1)

#### Makefile
```bash
make graph1
```

#### What It Does
- Creates `Phase-1/testcases/graphs/` directory
- Runs Python script to generate graph
- Outputs `graph.json`

#### Direct Command
```bash
# Create directories
mkdir -p Phase-1/testcases/graphs

# Run generator
cd Phase-1
python3 generator.py --graph-only
cd ..

# Check output
ls -lh Phase-1/testcases/graphs/graph.json
```

#### Manual Verification
```bash
# View graph structure
cat Phase-1/testcases/graphs/graph.json | jq '.meta'

# Count nodes and edges
cat Phase-1/testcases/graphs/graph.json | jq '.nodes | length'
cat Phase-1/testcases/graphs/graph.json | jq '.edges | length'
```

---

### 3. QUERY GENERATION (Phase-1)

#### Makefile
```bash
make queries1
```

#### What It Does
- Creates directories for queries and expected output
- Runs Python script to generate test cases
- Generates 3 query sets + expected outputs (configurable)

#### Direct Command
```bash
# Create directories
mkdir -p Phase-1/testcases/queries
mkdir -p Phase-1/testcases/expected_output

# Run generator
cd Phase-1
python3 generator.py --queries-only
cd ..

# Verify output
ls -1 Phase-1/testcases/queries/
ls -1 Phase-1/testcases/expected_output/
```

#### Manual Verification
```bash
# Count queries in each file
cat Phase-1/testcases/queries/queries_1.json | jq '.events | length'

# View first query
cat Phase-1/testcases/queries/queries_1.json | jq '.events[0]'

# View first expected output
cat Phase-1/testcases/expected_output/output_1.json | jq '.results[0]'
```

---

### 4. COMPILATION (Phase-1)

#### Makefile
```bash
make phase1
# or just
make run1  # (which triggers compilation first)
```

#### What It Does
- Compiles all Phase-1 C++ source files
- Links with proper include paths
- Generates `phase1` executable

#### Direct Command

**Option A: All in one line**
```bash
g++ -std=c++17 -Wall -Wextra -g -O2 \
  -I./Phase-1/ -I./Phase-1/src/ -I./Phase-1/src/algorithms/ \
  Phase-1/src/SampleDriver.cpp Phase-1/src/Graph.cpp \
  Phase-1/src/algorithms/algorithms.cpp \
  Phase-1/src/algorithms/knn.cpp \
  Phase-1/src/algorithms/shortest_path.cpp \
  -o phase1
```

**Option B: Step by step (for learning)**
```bash
# Set variables
SRC_DIR="Phase-1/src"
ALGO_DIR="$SRC_DIR/algorithms"

# Compile
g++ -std=c++17 -Wall -Wextra -g -O2 \
  -I./Phase-1/ \
  -I.$SRC_DIR/ \
  -I.$ALGO_DIR/ \
  $SRC_DIR/SampleDriver.cpp \
  $SRC_DIR/Graph.cpp \
  $ALGO_DIR/algorithms.cpp \
  $ALGO_DIR/knn.cpp \
  $ALGO_DIR/shortest_path.cpp \
  -o phase1

# Verify
ls -lh phase1
file phase1
```

#### Troubleshooting
```bash
# Check if all source files exist
ls Phase-1/src/*.cpp Phase-1/src/algorithms/*.cpp

# Check g++ version
g++ --version

# See compilation details
g++ -std=c++17 -Wall -Wextra -g -O2 \
  -I./Phase-1/ -I./Phase-1/src/ -I./Phase-1/src/algorithms/ \
  -v Phase-1/src/SampleDriver.cpp Phase-1/src/Graph.cpp \
  Phase-1/src/algorithms/*.cpp -o phase1
```

---

### 5. EXECUTION (Phase-1)

#### Makefile
```bash
make run1
```

#### What It Does
1. Ensures test data directories exist
2. Checks for `graph.json` and `queries/queries_1.json`
3. Compiles (if needed)
4. Runs executable with test case #1
5. Saves output

#### Direct Command

**Step 1: Create output directory**
```bash
mkdir -p Phase-1/testcases/generated_output
```

**Step 2: Verify input files exist**
```bash
# Check graph
test -f Phase-1/testcases/graphs/graph.json && echo "✓ graph.json exists" || echo "✗ Missing graph.json"

# Check queries
test -f Phase-1/testcases/queries/queries_1.json && echo "✓ queries_1.json exists" || echo "✗ Missing queries_1.json"
```

**Step 3: Run the executable**
```bash
./phase1 \
  Phase-1/testcases/graphs/graph.json \
  Phase-1/testcases/queries/queries_1.json \
  Phase-1/testcases/generated_output/output_1.json
```

**Step 4: Verify output**
```bash
# Check output file was created
test -f Phase-1/testcases/generated_output/output_1.json && echo "✓ output_1.json created"

# View first result
cat Phase-1/testcases/generated_output/output_1.json | jq '.results[0]'

# Count results
cat Phase-1/testcases/generated_output/output_1.json | jq '.results | length'
```

#### Run All Test Cases (Batch)
```bash
for i in 1 2 3; do
  echo "Running test case $i..."
  ./phase1 \
    Phase-1/testcases/graphs/graph.json \
    Phase-1/testcases/queries/queries_$i.json \
    Phase-1/testcases/generated_output/output_$i.json

  # Quick validation
  if [ $? -eq 0 ]; then
    echo "  ✓ Test case $i completed"
  else
    echo "  ✗ Test case $i failed"
  fi
done
```

---

### 6. CLEANUP (Both Phases)

#### Makefile
```bash
make clean
```

#### What It Does
- Removes all compiled executables (phase1, phase2)
- Removes generated output files
- Keeps source code and test data

#### Direct Command

**Option A: Clean both phases**
```bash
rm -f phase1 phase2
rm -f output.json Phase-1/output.json Phase-2/output.json
rm -f Phase-1/testcases/generated_output/*.json
rm -f Phase-2/testcases/*.json
```

**Option B: Clean only Phase-1**
```bash
rm -f phase1
rm -f Phase-1/testcases/generated_output/*.json
```

**Option C: Selective cleanup**
```bash
# Remove just executables
rm -f phase1 phase2

# Remove just outputs
rm -f Phase-1/testcases/generated_output/*.json
rm -f Phase-2/testcases/output_*.json

# Keep everything else (source, test data, etc.)
```

#### Check What Will Be Deleted
```bash
echo "Executables:"
ls -1 phase1 phase2 2>/dev/null

echo "Output files:"
find Phase-1 Phase-2 -name "output_*.json" -o -name "output.json" 2>/dev/null
```

---

## Advanced: Custom Commands

### Run with Verbose Output
```bash
# Compilation with detailed output
g++ -std=c++17 -Wall -Wextra -Wpedantic -g -O2 \
  -I./Phase-1/ -I./Phase-1/src/ -I./Phase-1/src/algorithms/ \
  Phase-1/src/SampleDriver.cpp Phase-1/src/Graph.cpp \
  Phase-1/src/algorithms/algorithms.cpp \
  Phase-1/src/algorithms/knn.cpp \
  Phase-1/src/algorithms/shortest_path.cpp \
  -o phase1 -v 2>&1 | head -50
```

### Generate with Different Parameters
```bash
# Edit config.json first
vi config.json

# Then generate
cd Phase-1
python3 generator.py --graph-only
python3 generator.py --queries-only
cd ..
```

### Benchmark Execution Time
```bash
# Time the execution
time ./phase1 \
  Phase-1/testcases/graphs/graph.json \
  Phase-1/testcases/queries/queries_1.json \
  Phase-1/testcases/generated_output/output_1.json
```

### Compare Results
```bash
# Diff expected vs actual
diff -u \
  Phase-1/testcases/expected_output/output_1.json \
  Phase-1/testcases/generated_output/output_1.json

# Or format-aware comparison
jq '.results[0]' Phase-1/testcases/expected_output/output_1.json
jq '.results[0]' Phase-1/testcases/generated_output/output_1.json
```

---

## Compiler Flags Explained

```bash
g++ [flags] [source files] -o [output name]
```

| Flag | Meaning |
|------|---------|
| `-std=c++17` | Use C++17 standard |
| `-Wall` | Enable all warnings |
| `-Wextra` | Enable extra warnings |
| `-g` | Include debug symbols |
| `-O2` | Optimize for speed |
| `-I./path/` | Include header path |
| `-o phase1` | Output executable name |

---

## File Structure After Each Step

### After `make graph1`
```
Phase-1/testcases/graphs/
└── graph.json                 ✓ Created
```

### After `make queries1`
```
Phase-1/testcases/
├── graphs/
│   └── graph.json             ✓ (unchanged)
├── queries/
│   ├── queries_1.json         ✓ Created
│   ├── queries_2.json         ✓ Created
│   └── queries_3.json         ✓ Created
└── expected_output/
    ├── output_1.json          ✓ Created
    ├── output_2.json          ✓ Created
    └── output_3.json          ✓ Created
```

### After `make run1`
```
.
├── phase1                     ✓ Created (executable)
└── Phase-1/testcases/
    └── generated_output/
        ├── output_1.json      ✓ Created
        ├── output_2.json      ✓ (if run multiple times)
        └── output_3.json      ✓ (if run multiple times)
```

---

## Which Should You Use?

### Use Makefile When
- ✅ You want simple, quick commands
- ✅ You're not debugging build issues
- ✅ You prefer shorter typing
- ✅ You want automated dependency handling

### Use Direct Commands When
- ✅ Makefile has issues or is unavailable
- ✅ You need to debug compilation errors
- ✅ You want to customize behavior (flags, paths)
- ✅ You're writing shell scripts
- ✅ You want to understand what's happening

---

## Quick Migration Guide

### From Makefile to Direct Commands

If you're used to Makefile, here's the translation:

```bash
# Old way (Makefile)
make graph1
make queries1
make run1
make clean

# New way (Direct commands)
# Graph
cd Phase-1 && python3 generator.py --graph-only && cd ..

# Queries
cd Phase-1 && python3 generator.py --queries-only && cd ..

# Compilation
g++ -std=c++17 -Wall -Wextra -g -O2 -I./Phase-1/ -I./Phase-1/src/ \
  -I./Phase-1/src/algorithms/ Phase-1/src/*.cpp Phase-1/src/algorithms/*.cpp -o phase1

# Execution
mkdir -p Phase-1/testcases/generated_output
./phase1 Phase-1/testcases/graphs/graph.json Phase-1/testcases/queries/queries_1.json \
  Phase-1/testcases/generated_output/output_1.json

# Cleanup
rm -f phase1 Phase-1/testcases/generated_output/*.json
```

---

## Troubleshooting Direct Commands

| Issue | Debug Command |
|-------|---------------|
| Source files not found | `ls Phase-1/src/**/*.cpp` |
| Headers not found | `find Phase-1 -name "*.hpp"` |
| Graph not found | `test -f Phase-1/testcases/graphs/graph.json && echo found` |
| Python import error | `python3 -c "import osmnx; print('OK')"` |
| Executable not created | `ls -la phase1; echo $?` |

---

## Summary

Both Makefile and direct commands achieve the same result. Choose based on your preference and use case. The direct commands give you more visibility into what's happening, while the Makefile provides convenience.

**Pro Tip**: Learn both! It helps you understand the build process better.
