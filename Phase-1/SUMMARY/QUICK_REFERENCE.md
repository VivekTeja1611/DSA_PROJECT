# Phase-1 Quick Reference Card

## What is Phase-1?

A **K-Nearest Neighbor system** that finds nearest restaurants/hospitals/cafes on Chicago's road network.

---

## ⚡ Fastest Way to Start

```bash
make graph1    # 1. Generate graph (15-20 sec)
make queries1  # 2. Generate tests (2-5 sec)
make run1      # 3. Build & run (5-10 sec)
```

**Done!** Check results in: `Phase-1/testcases/generated_output/output_1.json`

---

## 📁 Key Files

| File | What it is |
|------|-----------|
| `config.json` | Configuration (location, POIs, graph size) |
| `Phase-1/generator.py` | Creates test data |
| `Phase-1/src/SampleDriver.cpp` | Main program |
| `Phase-1/testcases/graphs/graph.json` | Input graph (roads + POIs) |
| `Phase-1/testcases/queries/queries_1.json` | Input queries (find K nearest) |
| `Phase-1/testcases/expected_output/output_1.json` | Expected answers |
| `Phase-1/testcases/generated_output/output_1.json` | Your program's answers |

---

## 🔨 Makefile Commands

```bash
make graph1          # Generate graph only
make queries1        # Generate queries & expected output (3 test cases)
make run1            # Build + Run with test case #1
make clean           # Remove all outputs
make help            # Show all commands
```

---

## 💻 Direct Commands (Without Makefile)

### 1. Generate Graph
```bash
cd Phase-1
python3 generator.py --graph-only
cd ..
```
Output: `Phase-1/testcases/graphs/graph.json`

### 2. Generate Queries
```bash
cd Phase-1
python3 generator.py --queries-only
cd ..
```
Outputs:
- `Phase-1/testcases/queries/queries_1.json` (and queries_2, 3)
- `Phase-1/testcases/expected_output/output_1.json` (and output_2, 3)

### 3. Compile C++
```bash
g++ -std=c++17 -Wall -Wextra -g -O2 \
  -I./Phase-1/ -I./Phase-1/src/ -I./Phase-1/src/algorithms/ \
  Phase-1/src/SampleDriver.cpp Phase-1/src/Graph.cpp \
  Phase-1/src/algorithms/algorithms.cpp \
  Phase-1/src/algorithms/knn.cpp \
  Phase-1/src/algorithms/shortest_path.cpp \
  -o phase1
```

### 4. Run Program (Test Case #1)
```bash
mkdir -p Phase-1/testcases/generated_output
./phase1 Phase-1/testcases/graphs/graph.json \
         Phase-1/testcases/queries/queries_1.json \
         Phase-1/testcases/generated_output/output_1.json
```

### 5. Run All Test Cases
```bash
for i in 1 2 3; do
  ./phase1 Phase-1/testcases/graphs/graph.json \
           Phase-1/testcases/queries/queries_$i.json \
           Phase-1/testcases/generated_output/output_$i.json
done
```

---

## 📊 Graph Structure

### Nodes (Intersections)
- ID: 0-based numbering
- Contains: latitude, longitude, list of POIs
- Count: ~200-300 nodes

### Edges (Streets)
- ID: 1000+
- Contains: source, target, distance, travel time, speed profile
- Count: ~350-500 edges

### POIs (Points of Interest)
- Types: restaurants, hospitals, cafes, schools, banks, supermarkets, bakeries
- Associated: With nearest intersection nodes

---

## 📝 Query Format (queries.json)

```json
{
  "id": 1,
  "type": "knn",
  "poi": "restaurant",
  "query_point": {"lat": 41.88, "lon": -87.62},
  "k": 5,
  "metric": "shortest_path"
}
```

---

## 📤 Output Format (output.json)

```json
{
  "id": 1,
  "nodes": [15, 42, 88, 127, 200],
  "processing_time": 0.234
}
```

---

## ⚙️ Configuration (config.json)

Key settings:
```json
{
  "phase1": {
    "distance_meters": 500,      // ← Graph size (500m = small, 1000m = large)
    "num_queries": 25,           // ← Queries per test case
    "num_testcases": 3,          // ← Number of test sets to generate
    "place_name": "The Loop, Chicago, Illinois, USA"
  }
}
```

---

## 🚀 Performance Expectations

| Operation | Time |
|-----------|------|
| Graph generation | 15-20 sec |
| Query generation | 2-5 sec per test case |
| Single KNN query | 0.1-2 sec |
| Full test run (25 queries) | 5-10 sec |

---

## ✅ Validation

Compare your output with expected output:
```bash
diff Phase-1/testcases/expected_output/output_1.json \
     Phase-1/testcases/generated_output/output_1.json
```

If identical → ✅ Your implementation is correct!

---

## 🐛 Common Issues & Fixes

| Problem | Solution |
|---------|----------|
| `Graph file not found` | Run `make graph1` |
| `Queries file not found` | Run `make queries1` |
| `Can't open JSON file` | Ensure paths are correct |
| `ModuleNotFoundError: osmnx` | Run `pip3 install osmnx networkx numpy geopy` |
| `g++: command not found` | Install g++: `apt-get install g++` |
| `Network error downloading OSM` | Check internet, wait, retry |

---

## 📚 Algorithms

### KNN (K-Nearest Neighbor)
- **Input**: Query location, K, POI type
- **Output**: K nearest POIs
- **Metrics**: `shortest_path` (via roads) or `euclidean` (straight line)

### Shortest Path
- **Algorithm**: A* search
- **Input**: Start node, end node
- **Output**: Optimal path and distance

---

## 🔗 File Dependencies

```
config.json
    ↓
Phase-1/generator.py
    ├→ graph.json (generated)
    ├→ queries_1.json (generated)
    ├→ queries_2.json (generated)
    ├→ queries_3.json (generated)
    ├→ output_1.json (expected)
    ├→ output_2.json (expected)
    └→ output_3.json (expected)

Phase-1/src/SampleDriver.cpp
    ├→ reads: graph.json
    ├→ reads: queries_1.json
    ├→ writes: output_1.json (generated)
    └→ calls: knn.cpp, shortest_path.cpp
```

---

## 📋 Workflow Checklist

- [ ] Run `make graph1` (generates graph.json)
- [ ] Run `make queries1` (generates queries + expected output)
- [ ] Verify files exist:
  - [ ] `Phase-1/testcases/graphs/graph.json`
  - [ ] `Phase-1/testcases/queries/queries_1.json`
  - [ ] `Phase-1/testcases/expected_output/output_1.json`
- [ ] Run `make run1` (compile and execute)
- [ ] Verify output:
  - [ ] `Phase-1/testcases/generated_output/output_1.json` exists
  - [ ] Output matches expected output (or close enough)
- [ ] Run all 3 test cases: `make run1` (or manual loop)
- [ ] Compare all outputs: `diff expected_output/ generated_output/`

---

## 🎯 Success Criteria

✅ Graph generates successfully
✅ Queries generate successfully
✅ Program compiles without errors
✅ Program runs without crashes
✅ Output format is correct
✅ Results match expected output

---

## 📞 Need Help?

1. Read full guide: `Phase-1/PHASE1_GUIDE.md`
2. Read full report: `Phase-1/PHASE1_REPORT.md`
3. Check file paths are correct
4. Ensure all dependencies installed
5. Check `config.json` settings

---

**Print this card and keep it handy!** 🎯
