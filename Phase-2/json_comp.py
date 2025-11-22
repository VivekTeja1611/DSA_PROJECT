#!/usr/bin/env python3
"""
compare_json.py — Compare two JSON files for equality.
Usage:
    python compare_json.py file1.json file2.json
"""

import json
import sys
from pathlib import Path
from deepdiff import DeepDiff  # pip install deepdiff

def load_json(path: Path):
    """Load a JSON file and return parsed data."""
    try:
        with open(path, "r", encoding="utf-8") as f:
            return json.load(f)
    except Exception as e:
        print(f"❌ Error reading {path}: {e}")
        sys.exit(1)

def main():
    if len(sys.argv) != 3:
        print("Usage: python compare_json.py file1.json file2.json")
        sys.exit(1)

    file1, file2 = Path(sys.argv[1]), Path(sys.argv[2])

    if not file1.exists() or not file2.exists():
        print("❌ One or both files do not exist.")
        sys.exit(1)

    data1, data2 = load_json(file1), load_json(file2)

    # Compare using deep structural diff
    diff = DeepDiff(data1, data2, ignore_order=True, significant_digits=6)

    if not diff:
        print("✅ The two JSON files are identical!")
    else:
        print("❌ The two JSON files differ.")
        print(f"  Differences found ({len(diff)} groups):\n")
        for key, val in diff.items():
            print(f"{key}: {val}")
            break  # show only first diff group for brevity
        print("\nTip: remove 'break' in script to show all differences.")

if __name__ == "__main__":
    main()
