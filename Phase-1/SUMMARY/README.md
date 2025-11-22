# Phase-1 Documentation Hub

Welcome to Phase-1! This directory contains a complete K-Nearest Neighbor system for finding Points of Interest on Chicago's road network.

## 📚 Documentation Guide

### For Different Use Cases

| Your Question | Read This | Time |
|---------------|-----------|------|
| "What is Phase-1?" | [PHASE1_REPORT.md](PHASE1_REPORT.md) | 10 min |
| "How do I use it?" | [PHASE1_GUIDE.md](PHASE1_GUIDE.md) | 15 min |
| "Quick commands?" | [QUICK_REFERENCE.md](QUICK_REFERENCE.md) | 2 min |
| "Makefile vs direct?" | [MAKEFILE_VS_DIRECT_COMMANDS.md](MAKEFILE_VS_DIRECT_COMMANDS.md) | 10 min |
| "How does it work?" | [ARCHITECTURE_OVERVIEW.md](ARCHITECTURE_OVERVIEW.md) | 15 min |
| "I'm in a hurry" | [QUICK_START](#quick-start) below | 2 min |

---

## ⚡ Quick Start

### Three Commands to Get Started

```bash
# 1. Generate the graph (15-20 seconds)
make graph1

# 2. Generate test cases (2-5 seconds)
make queries1

# 3. Build and run (5-10 seconds)
make run1
```

**That's it!** Your results are in:
```
Phase-1/testcases/generated_output/output_1.json
```

### Validation

Compare your output with expected:
```bash
diff Phase-1/testcases/expected_output/output_1.json \
     Phase-1/testcases/generated_output/output_1.json
```

If identical → ✅ Success!

---

## 📖 Complete Documentation

### 1. **PHASE1_REPORT.md** - Full Project Report
- What problem does it solve?
- Technical architecture
- Algorithms (KNN, A*, graph updates)
- Test case generation methodology
- Performance expectations
- Quality metrics
- **Best for**: Understanding the overall system

### 2. **PHASE1_GUIDE.md** - Complete User Guide
- Project overview
- Step-by-step instructions
- How to generate graphs
- How to generate test cases
- How to build and run
- Configuration options
- Troubleshooting
- **Best for**: Following along with detailed instructions

### 3. **QUICK_REFERENCE.md** - One-Page Cheat Sheet
- Fastest commands
- Key files
- Makefile commands
- Direct commands
- Graph structure
- Common issues
- **Best for**: Quick lookup while working

### 4. **MAKEFILE_VS_DIRECT_COMMANDS.md** - Command Reference
- Makefile commands explained
- Equivalent direct commands
- What each command does
- Compiler flags explained
- Troubleshooting
- **Best for**: Learning command-line alternatives

### 5. **ARCHITECTURE_OVERVIEW.md** - System Design
- Data flow diagrams
- Component interactions
- Memory layout
- Algorithm flowcharts
- Performance analysis
- Success indicators
- **Best for**: Understanding internals

---

## 🎯 Workflow

### Standard Workflow

```
Step 1: Generate Graph
   Command: make graph1
   Output:  Phase-1/testcases/graphs/graph.json
   Time:    15-20 seconds

         ↓

Step 2: Generate Queries & Expected Output
   Command: make queries1
   Output:  Phase-1/testcases/queries/queries_1.json
            Phase-1/testcases/queries/queries_2.json
            Phase-1/testcases/queries/queries_3.json
            Phase-1/testcases/expected_output/output_1.json
            Phase-1/testcases/expected_output/output_2.json
            Phase-1/testcases/expected_output/output_3.json
   Time:    2-5 seconds

         ↓

Step 3: Build & Run
   Command: make run1
   Output:  Phase-1/testcases/generated_output/output_1.json
   Time:    5-10 seconds total (1-2 compilation + 5-10 execution)

         ↓

Step 4: Validate
   Command: diff expected_output/ generated_output/
   Result:  ✓ PASS or ✗ FAIL
   Time:    1 second
```

---

## 📁 Directory Structure

```
Phase-1/
├── src/                          C++ source code
│   ├── SampleDriver.cpp          Main program
│   ├── Graph.cpp/.hpp            Graph data structure
│   └── algorithms/
│       ├── algorithms.cpp/.hpp   Core algorithms
│       ├── knn.cpp/.hpp          K-Nearest Neighbor
│       └── shortest_path.cpp/.hpp Shortest path (A*)
│
├── generator.py                  Python test generator
├── config.json (in root)         Configuration
│
├── testcases/
│   ├── graphs/graph.json         Input: Road network
│   ├── queries/queries_N.json    Input: Test queries
│   ├── expected_output/          Expected results (from Python)
│   └── generated_output/         Your program's results
│
└── Documentation (this folder)
    ├── README.md (you are here)
    ├── PHASE1_REPORT.md
    ├── PHASE1_GUIDE.md
    ├── QUICK_REFERENCE.md
    ├── MAKEFILE_VS_DIRECT_COMMANDS.md
    └── ARCHITECTURE_OVERVIEW.md
```

---

## 🚀 Get Started

### For Beginners
1. Read [PHASE1_REPORT.md](PHASE1_REPORT.md) (understand what it does)
2. Read [PHASE1_GUIDE.md](PHASE1_GUIDE.md) (step-by-step instructions)
3. Run the commands
4. Read [ARCHITECTURE_OVERVIEW.md](ARCHITECTURE_OVERVIEW.md) (understand how)

### For Experienced Developers
1. Skim [QUICK_REFERENCE.md](QUICK_REFERENCE.md)
2. Run: `make graph1 && make queries1 && make run1`
3. Validate your output
4. Read [ARCHITECTURE_OVERVIEW.md](ARCHITECTURE_OVERVIEW.md) if curious about internals

### For Command-Line Users
1. See [MAKEFILE_VS_DIRECT_COMMANDS.md](MAKEFILE_VS_DIRECT_COMMANDS.md)
2. Use direct commands instead of make
3. Full control over build process

---

## 📋 Key Concepts

### Graph
A road network with:
- **Nodes**: ~250 intersections in Chicago Loop
- **Edges**: ~400 streets connecting them
- **POIs**: Restaurants, hospitals, cafes, etc. attached to nodes

### Query
Request to find K nearest POIs from a location:
```json
{
  "poi": "restaurant",
  "query_point": {"lat": 41.88, "lon": -87.62},
  "k": 5,
  "metric": "shortest_path"
}
```

### Algorithm
1. **KNN**: Find K nearest neighbors of a given type
2. **A***: Shortest path with heuristic search
3. **Graph Updates**: Add/remove/modify edges dynamically

### Output
Results showing K nearest POIs:
```json
{
  "nodes": [15, 42, 88, 127, 200],
  "processing_time": 0.234
}
```

---

## ⚙️ Configuration

Edit `../config.json` to customize:

```json
{
  "phase1": {
    "distance_meters": 500,    ← Graph size (500m = small, 1000m = large)
    "num_queries": 25,         ← Queries per test case
    "num_testcases": 3,        ← Number of independent test sets
    "place_name": "The Loop, Chicago, Illinois, USA",
    "poi_tags": {
      "amenity": ["restaurant", "cafe", "hospital"],
      "shop": ["supermarket", "bakery"]
    }
  }
}
```

Changes affect:
- Graph size
- Number of queries
- POI types available

---

## ✅ Validation Checklist

Before running code:
- [ ] `config.json` exists in project root
- [ ] Internet connection available (for OSM download)
- [ ] Python 3.8+ installed
- [ ] g++ compiler installed
- [ ] Required Python packages: `pip3 install osmnx networkx numpy geopy`

After running code:
- [ ] graph.json created (200KB, ~250 nodes)
- [ ] queries_1.json created (25 queries)
- [ ] output_1.json created with results
- [ ] Format matches expected_output/

---

## 🔧 Dependencies

### Python Libraries
```bash
pip3 install osmnx geopy networkx numpy
```

### Tools
- Python 3.8+
- g++ 9.0+ (C++17 support)
- Make (optional, for Makefile)

### APIs
- OpenStreetMap (free, no API key needed)

---

## 📊 Performance

| Task | Time | Output Size |
|------|------|------------|
| Graph generation | 15-20 sec | 100-200 KB |
| Query generation | 2-5 sec | 50-100 KB |
| Compilation | 1-2 sec | 500 KB executable |
| Execution (25 queries) | 5-10 sec | 50-100 KB |
| **Total** | **~40 sec** | **~1 MB** |

---

## 🐛 Troubleshooting

### "Graph not found"
```bash
make graph1  # Generate it first
```

### "Queries not found"
```bash
make queries1  # Generate them first
```

### "ModuleNotFoundError: osmnx"
```bash
pip3 install osmnx
```

### "Compilation error"
```bash
g++ --version  # Check it's installed
# Or use: make run1  (uses correct flags)
```

---

## 📞 Support

### Still confused?

| For | Read |
|-----|------|
| Quick answers | [QUICK_REFERENCE.md](QUICK_REFERENCE.md) |
| Step-by-step | [PHASE1_GUIDE.md](PHASE1_GUIDE.md) |
| Deep understanding | [ARCHITECTURE_OVERVIEW.md](ARCHITECTURE_OVERVIEW.md) |
| Commands | [MAKEFILE_VS_DIRECT_COMMANDS.md](MAKEFILE_VS_DIRECT_COMMANDS.md) |
| What it does | [PHASE1_REPORT.md](PHASE1_REPORT.md) |

---

## 🎓 Learning Path

### Level 1: User (How to run it)
- Read: [QUICK_REFERENCE.md](QUICK_REFERENCE.md)
- Time: 2 minutes
- Learn: Commands and basic workflow

### Level 2: Practitioner (How to use it)
- Read: [PHASE1_GUIDE.md](PHASE1_GUIDE.md)
- Time: 15 minutes
- Learn: Detailed usage, configuration, troubleshooting

### Level 3: Developer (How it works)
- Read: [PHASE1_REPORT.md](PHASE1_REPORT.md) + [ARCHITECTURE_OVERVIEW.md](ARCHITECTURE_OVERVIEW.md)
- Time: 25 minutes
- Learn: Architecture, algorithms, design decisions

### Level 4: Engineer (How to extend it)
- Read: [MAKEFILE_VS_DIRECT_COMMANDS.md](MAKEFILE_VS_DIRECT_COMMANDS.md)
- Time: 10 minutes
- Learn: Build process, customization, optimization

---

## 📝 File Sizes & Scope

| Document | Lines | Purpose | Audience |
|----------|-------|---------|----------|
| PHASE1_REPORT.md | 400+ | Project overview & design | Everyone |
| PHASE1_GUIDE.md | 500+ | Complete user guide | Users & developers |
| QUICK_REFERENCE.md | 300+ | One-page reference | Power users |
| MAKEFILE_VS_DIRECT_COMMANDS.md | 400+ | Command comparison | Advanced users |
| ARCHITECTURE_OVERVIEW.md | 500+ | System internals | Developers |
| README.md (this file) | 250+ | Documentation hub | Everyone |

**Total**: ~2000 lines of documentation = Production quality

---

## 🎯 Next Steps

1. **First time?** → Read [PHASE1_REPORT.md](PHASE1_REPORT.md)
2. **Want to run it?** → Read [PHASE1_GUIDE.md](PHASE1_GUIDE.md) or [QUICK_REFERENCE.md](QUICK_REFERENCE.md)
3. **In a hurry?** → Just run `make graph1 && make queries1 && make run1`
4. **Want details?** → Read [ARCHITECTURE_OVERVIEW.md](ARCHITECTURE_OVERVIEW.md)

---

## 📌 Important Files Checklist

Before running anything:
- [ ] `config.json` in project root ✓
- [ ] `generator.py` in Phase-1/ ✓
- [ ] `Phase-1/src/SampleDriver.cpp` ✓
- [ ] `Phase-1/src/Graph.cpp` ✓
- [ ] `Phase-1/src/algorithms/*.cpp` ✓
- [ ] `Makefile` in project root ✓

After generation:
- [ ] `Phase-1/testcases/graphs/graph.json` ✓
- [ ] `Phase-1/testcases/queries/queries_*.json` ✓
- [ ] `Phase-1/testcases/expected_output/output_*.json` ✓

After compilation:
- [ ] `phase1` executable in root ✓

After execution:
- [ ] `Phase-1/testcases/generated_output/output_*.json` ✓

---

## 🏆 Success Indicators

✅ **Graph Generated**
- File: `Phase-1/testcases/graphs/graph.json` exists
- Size: 100-200 KB
- Content: 200+ nodes, 400+ edges

✅ **Queries Generated**
- Files: `Phase-1/testcases/queries/queries_*.json` exist
- Count: 3 query files (configurable)
- Each: 25 queries

✅ **Program Compiled**
- File: `phase1` executable exists in root
- Size: 500 KB+
- Status: Runs without errors

✅ **Program Executed**
- File: `Phase-1/testcases/generated_output/output_*.json` exists
- Format: Valid JSON with results
- Count: Matches # of queries

✅ **Output Validated**
- Comparison: Generated ≈ Expected
- Format: Identical structure
- Accuracy: K results returned per query

---

## 💡 Pro Tips

1. **First time?** Follow [PHASE1_GUIDE.md](PHASE1_GUIDE.md) step-by-step
2. **Debugging?** Use `cat` and `jq` to inspect JSON files
3. **Comparing?** Use `diff` tool to compare outputs
4. **Customizing?** Edit `config.json` before generating
5. **Timing?** Use `time` command: `time make run1`
6. **Batch testing?** Run script for all 3 test cases
7. **Memory usage?** Monitor with `top` during execution

---

## 📄 Documentation Standards

All documents follow:
- ✅ Clear structure with headers
- ✅ Code examples for every concept
- ✅ Troubleshooting sections
- ✅ Cross-references to other docs
- ✅ Professional formatting
- ✅ Practical, not theoretical

---

## Version Info

- **Phase-1 Status**: Complete & Ready
- **Documentation Version**: 1.0
- **Last Updated**: November 9, 2025
- **Compatibility**: C++17, Python 3.8+

---

## Start Here

```bash
# The absolute quickest way
make graph1 && make queries1 && make run1

# Then read this
echo "Check Phase-1/testcases/generated_output/output_1.json"
cat Phase-1/testcases/generated_output/output_1.json

# Then validate
diff Phase-1/testcases/expected_output/output_1.json \
     Phase-1/testcases/generated_output/output_1.json
```

**Happy coding!** 🚀

---

## Document Map

```
README.md (You are here)
    ├─→ PHASE1_REPORT.md (What & Why)
    ├─→ PHASE1_GUIDE.md (How-To)
    ├─→ QUICK_REFERENCE.md (Quick Lookup)
    ├─→ MAKEFILE_VS_DIRECT_COMMANDS.md (Advanced)
    └─→ ARCHITECTURE_OVERVIEW.md (Deep Dive)
```

---

**Questions?** See the appropriate documentation above.
**Ready to start?** Run `make graph1 && make queries1 && make run1`
**Want to understand?** Read [PHASE1_REPORT.md](PHASE1_REPORT.md)
