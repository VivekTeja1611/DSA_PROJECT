# Phase-1 Project Guide

## Overview

**Phase-1** is a graph-based algorithm project that:
- Downloads real-world street network data from OpenStreetMap (OSM)
- Converts it into a custom graph format
- Generates test queries (K-Nearest Neighbor searches)
- Executes algorithms and compares results with expected output

### Project Components

| Component | Purpose |
|-----------|---------|
| **Graph** | Road network with nodes (intersections) and edges (streets) |
| **POIs** | Points of Interest (restaurants, hospitals, cafes, etc.) |
| **Queries** | Commands to find K-nearest POIs from a starting point |
| **Output** | Results from algorithm execution |

---

## Quick Start

### Option 1: Using Makefile (Easiest)
```bash
# Generate graph
make graph1

# Generate queries & expected output
make queries1

# Build and run Phase-1
make run1
```

### Option 2: Using Direct Commands
```bash
# Generate graph
cd Phase-1
python3 generator.py --graph-only

# Generate queries
python3 generator.py --queries-only

# Build
cd ..
g++ -std=c++17 -Wall -Wextra -g -O2 \
  -I./Phase-1/ -I./Phase-1/src/ -I./Phase-1/src/algorithms/ \
  Phase-1/src/SampleDriver.cpp Phase-1/src/Graph.cpp \
  Phase-1/src/algorithms/algorithms.cpp Phase-1/src/algorithms/knn.cpp \
  Phase-1/src/algorithms/shortest_path.cpp -o phase1

# Run
./phase1 Phase-1/testcases/graphs/graph.json Phase-1/testcases/queries/queries_1.json Phase-1/testcases/generated_output/output_1.json
```

---

## Project Structure

```
Phase-1/
├── src/
│   ├── SampleDriver.cpp         # Main entry point
│   ├── Graph.cpp / Graph.hpp     # Graph data structure
│   └── algorithms/
│       ├── algorithms.cpp/hpp    # Core algorithms
│       ├── knn.cpp/hpp           # K-Nearest Neighbor implementation
│       └── shortest_path.cpp/hpp # Shortest path (A* algorithm)
├── generator.py                  # Test case generator
├── config.json (root)            # Configuration file
├── testcases/
│   ├── graphs/                   # Generated graph files
│   ├── queries/                  # Query files
│   ├── expected_output/          # Expected results from generator
│   └── generated_output/         # Results from your algorithm
└── cache/                        # OSM data cache (speeds up generation)
```

---

## Step 1: Generate Graph

### What it does:
- Downloads street network for **The Loop, Chicago** (configurable in `config.json`)
- Associates POIs (restaurants, hospitals, etc.) with nearest intersections
- Exports as `graph.json` with:
  - **Nodes**: Intersections with coordinates and POIs
  - **Edges**: Streets with distance, travel time, and speed profile

### File Location:
```
Phase-1/testcases/graphs/graph.json
```

### Makefile Command:
```bash
make graph1
```

### Direct Command:
```bash
cd Phase-1
python3 generator.py --graph-only
```

### What Gets Created:
- `Phase-1/testcases/graphs/graph.json` - The actual graph

---

## Step 2: Generate Test Cases (Queries & Expected Output)

### What it does:
- Reads the previously generated `graph.json`
- Generates random K-Nearest Neighbor queries
- Solves them using NetworkX library
- Creates:
  - `queries_N.json` - Query definitions
  - `output_N.json` - Expected answers

### File Locations:
```
Phase-1/testcases/queries/queries_1.json          (query #1)
Phase-1/testcases/queries/queries_2.json          (query #2)
Phase-1/testcases/queries/queries_3.json          (query #3)
Phase-1/testcases/expected_output/output_1.json   (expected #1)
Phase-1/testcases/expected_output/output_2.json   (expected #2)
Phase-1/testcases/expected_output/output_3.json   (expected #3)
```

### Makefile Command:
```bash
make queries1
```

### Direct Command:
```bash
cd Phase-1
python3 generator.py --queries-only
```

### Configuration (in `config.json`):
```json
{
  "phase1": {
    "num_queries": 25,           // Number of queries per test case
    "num_testcases": 3,          // Generate 3 query sets
    "distance_meters": 500,      // Graph size (500m radius)
    ...
  }
}
```

---

## Step 3: Build & Run C++ Program

### What it does:
1. Compiles C++ source files with the graph and algorithm implementations
2. Loads `graph.json`
3. Reads `queries_1.json`
4. Executes KNN algorithm
5. Saves results to `output_1.json`

### Makefile Command:
```bash
make run1
```

### Direct Command:

**Build:**
```bash
cd Phase-1  # (if not already there)
cd ..       # back to root

g++ -std=c++17 -Wall -Wextra -g -O2 \
  -I./Phase-1/ \
  -I./Phase-1/src/ \
  -I./Phase-1/src/algorithms/ \
  Phase-1/src/SampleDriver.cpp \
  Phase-1/src/Graph.cpp \
  Phase-1/src/algorithms/algorithms.cpp \
  Phase-1/src/algorithms/knn.cpp \
  Phase-1/src/algorithms/shortest_path.cpp \
  -o phase1
```

**Run:**
```bash
mkdir -p Phase-1/testcases/generated_output
./phase1 \
  Phase-1/testcases/graphs/graph.json \
  Phase-1/testcases/queries/queries_1.json \
  Phase-1/testcases/generated_output/output_1.json
```

**Expected Output:**
```
✓ Phase-1 completed. Results saved to Phase-1/testcases/generated_output/output_1.json
```

---

## Makefile Commands Reference

### Phase-1 Commands

| Command | Purpose |
|---------|---------|
| `make graph1` | Generate graph only |
| `make queries1` | Generate queries & expected output |
| `make run1` | Build + Run (requires graph & queries) |
| `make help` | Show all available commands |
| `make clean` | Remove all build artifacts |

### Examples

```bash
# One-by-one (recommended for debugging)
make graph1
make queries1
make run1

# Clean everything
make clean

# See all available commands
make help
```

---

## Configuration (`config.json`)

Edit `config.json` in the project root to customize test case generation:

```json
{
  "phase1": {
    "enabled": true,
    "place_name": "The Loop, Chicago, Illinois, USA",
    "network_type": "all",
    "distance_meters": 500,           // ← Graph radius
    "num_queries": 25,                // ← Queries per test case
    "testcase_id": 2,
    "num_testcases": 3,               // ← Number of query sets
    "poi_tags": {
      "amenity": ["restaurant", "cafe", "hospital", "school", "bank"],
      "shop": ["supermarket", "bakery"]
    },
    "road_speeds_kmh": {
      "motorway": 100,
      "residential": 30,
      ...
    }
  }
}
```

### Key Parameters:
- **`distance_meters`**: Radius of graph from Chicago center (500m = ~0.3 miles)
- **`num_queries`**: How many KNN queries to generate per test case
- **`num_testcases`**: Number of independent query sets to create
- **`poi_tags`**: What types of POIs to search for

---

## Graph Format (graph.json)

```json
{
  "meta": {
    "id": "testcase_1",
    "nodes": 250,
    "description": "OSM network..."
  },
  "nodes": [
    {
      "id": 0,
      "lat": 41.8845,
      "lon": -87.6233,
      "pois": ["Restaurant", "Cafe"]
    },
    ...
  ],
  "edges": [
    {
      "id": 1000,
      "u": 0,
      "v": 1,
      "length": 123.45,
      "average_time": 8.5,
      "speed_profile": [15.2, 14.8, ...],  // 96 values (15-min intervals)
      "oneway": false,
      "road_type": "residential"
    },
    ...
  ]
}
```

---

## Query Format (queries.json)

```json
{
  "meta": {"id": "qset_1"},
  "events": [
    {
      "id": 1,
      "type": "knn",
      "poi": "restaurant",
      "query_point": {
        "lat": 41.8845,
        "lon": -87.6233
      },
      "k": 5,
      "metric": "shortest_path"
    },
    ...
  ]
}
```

---

## Output Format (output.json)

### Expected Output (from `expected_output/output_1.json`):
```json
{
  "meta": {"id": "qset_1"},
  "results": [
    {
      "id": 1,
      "nodes": [15, 42, 88, 127, 200],
      "processing_time": 2.345
    },
    ...
  ]
}
```

### Generated Output (from `generated_output/output_1.json`):
Same format - your algorithm should produce this.

---

## Troubleshooting

### Issue: "Graph file not found"
```bash
# Run graph generation first
make graph1
```

### Issue: "Queries file not found"
```bash
# Run queries generation
make queries1
```

### Issue: Python imports error
```bash
# Install required packages
pip3 install osmnx geopy networkx numpy
```

### Issue: C++ compilation error
```bash
# Ensure g++ is installed (Ubuntu/WSL)
sudo apt-get install g++

# Use the correct compiler flags
make run1  # (uses correct flags from Makefile)
```

### Issue: Permission denied on executables
```bash
chmod +x Phase-1/generate_multiple_testcases.sh
chmod +x Phase-1/run_testcases.sh
```

---

## Complete Workflow Example

```bash
# 1. Generate graph
make graph1
# Output: Phase-1/testcases/graphs/graph.json ✓

# 2. Generate queries (3 test cases)
make queries1
# Output:
#   - Phase-1/testcases/queries/queries_1.json
#   - Phase-1/testcases/queries/queries_2.json
#   - Phase-1/testcases/queries/queries_3.json
#   - Phase-1/testcases/expected_output/output_1.json
#   - Phase-1/testcases/expected_output/output_2.json
#   - Phase-1/testcases/expected_output/output_3.json ✓

# 3. Build and run with test case 1
make run1
# Output: Phase-1/testcases/generated_output/output_1.json ✓

# 4. Compare results (manual check)
# Check if Phase-1/testcases/generated_output/output_1.json
# matches Phase-1/testcases/expected_output/output_1.json
```

---

## Direct Commands Cheat Sheet

### Generate Everything (Graph + 3 Query Sets)
```bash
cd Phase-1
python3 generator.py
cd ..
```

### Generate Only Graph
```bash
cd Phase-1
python3 generator.py --graph-only
cd ..
```

### Generate Only Queries (assumes graph.json exists)
```bash
cd Phase-1
python3 generator.py --queries-only
cd ..
```

### Compile Phase-1
```bash
g++ -std=c++17 -Wall -Wextra -g -O2 \
  -I./Phase-1/ -I./Phase-1/src/ -I./Phase-1/src/algorithms/ \
  Phase-1/src/SampleDriver.cpp Phase-1/src/Graph.cpp \
  Phase-1/src/algorithms/algorithms.cpp Phase-1/src/algorithms/knn.cpp \
  Phase-1/src/algorithms/shortest_path.cpp -o phase1
```

### Run Phase-1 (Test Case 1)
```bash
mkdir -p Phase-1/testcases/generated_output
./phase1 \
  Phase-1/testcases/graphs/graph.json \
  Phase-1/testcases/queries/queries_1.json \
  Phase-1/testcases/generated_output/output_1.json
```

### Run Phase-1 (Test Case 2)
```bash
./phase1 \
  Phase-1/testcases/graphs/graph.json \
  Phase-1/testcases/queries/queries_2.json \
  Phase-1/testcases/generated_output/output_2.json
```

### Run Phase-1 (Test Case 3)
```bash
./phase1 \
  Phase-1/testcases/graphs/graph.json \
  Phase-1/testcases/queries/queries_3.json \
  Phase-1/testcases/generated_output/output_3.json
```

---

## Key Algorithms Used

### K-Nearest Neighbor (KNN)
- **Input**: Query point, K value, POI type
- **Output**: K nearest POIs
- **Metrics**: `shortest_path` (distance along roads) or `euclidean` (straight-line distance)

### Shortest Path
- **Algorithm**: A* search
- **Input**: Source node, target node
- **Output**: Shortest path and total distance/time

### Graph Updates
- **Remove Edge**: Temporarily delete an edge from the graph
- **Modify Edge**: Update edge properties (length, speed profile, etc.)

---

## Performance Notes

- **Graph Generation**: ~10-20 seconds (includes OSM download)
- **Query Generation**: ~2-5 seconds
- **KNN Query**: ~0.1-2 seconds per query (depending on K and graph size)
- **Full Test Run**: ~5-10 seconds for 25 queries

---

## Next Steps

1. ✅ Read this guide
2. ✅ Run `make graph1` to generate the graph
3. ✅ Run `make queries1` to generate test cases
4. ✅ Run `make run1` to execute your implementation
5. ✅ Compare `generated_output/` with `expected_output/`
6. ✅ Debug and improve your KNN implementation

---

## Tips for Debugging

### View Graph Structure
```bash
# Check graph.json
cat Phase-1/testcases/graphs/graph.json | head -50
```

### View Query Format
```bash
# Check queries.json
cat Phase-1/testcases/queries/queries_1.json | head -30
```

### View Expected Output
```bash
# Check expected output
cat Phase-1/testcases/expected_output/output_1.json | head -30
```

### View Your Output
```bash
# Check generated output
cat Phase-1/testcases/generated_output/output_1.json | head -30
```

### Compare Outputs
```bash
# Use diff to compare
diff Phase-1/testcases/expected_output/output_1.json \
     Phase-1/testcases/generated_output/output_1.json
```

---

## Support

For issues with:
- **Graph Generation**: Check `config.json` and internet connection (needs OSM access)
- **Python**: Ensure `pip3 install osmnx geopy networkx numpy` runs successfully
- **C++ Compilation**: Check g++ version: `g++ --version`
- **File Paths**: Ensure you're in the project root when running commands
