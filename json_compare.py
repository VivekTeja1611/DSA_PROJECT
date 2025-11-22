import json
import sys

def compare_json(obj1, obj2, path=""):
    differences = []

    if isinstance(obj1, dict) and isinstance(obj2, dict):
        keys1, keys2 = set(obj1.keys()), set(obj2.keys())
        for key in sorted(keys1 | keys2):
            new_path = f"{path}.{key}" if path else key
            if key not in obj2:
                differences.append(f"❌ Key '{new_path}' missing in second JSON")
            elif key not in obj1:
                differences.append(f"❌ Key '{new_path}' missing in first JSON")
            else:
                differences.extend(compare_json(obj1[key], obj2[key], new_path))

    elif isinstance(obj1, list) and isinstance(obj2, list):
        min_len = min(len(obj1), len(obj2))
        if len(obj1) != len(obj2):
            differences.append(
                f"⚠️ List length mismatch at '{path}': {len(obj1)} vs {len(obj2)}"
            )
        for i in range(min_len):
            differences.extend(compare_json(obj1[i], obj2[i], f"{path}[{i}]"))

    else:
        if obj1 != obj2:
            # shorten long strings or lists for readability
            val1 = str(obj1)
            val2 = str(obj2)
            if len(val1) > 120: val1 = val1[:117] + "..."
            if len(val2) > 120: val2 = val2[:117] + "..."
            differences.append(f"🔸 Difference at '{path}': {val1} ≠ {val2}")

    return differences


def main(file1, file2):
    with open(file1, "r", encoding="utf-8") as f1, open(file2, "r", encoding="utf-8") as f2:
        data1 = json.load(f1)
        data2 = json.load(f2)

    diffs = compare_json(data1, data2)
    if not diffs:
        print("✅ The two JSON files are identical.")
    else:
        print(f"❌ Found {len(diffs)} differences:\n")
        for diff in diffs:
            print(diff)


if __name__ == "__main__":
    if len(sys.argv) != 3:
        print("Usage: python compare_json_verbose.py <file1.json> <file2.json>")
        sys.exit(1)
    main(sys.argv[1], sys.argv[2])
