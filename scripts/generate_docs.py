#!/usr/bin/env python3
"""Generates per-folder README.md files and updates ROADMAP.md checkboxes."""

import re
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent

TITLES = {
    "01_cpp_fundamentals": ("01. C++ Fundamentals", "Core C++17 language features, fast I/O, bit manipulation, lambdas, comparators, and contest idioms."),
    "02_stl": ("02. STL", "Standard Template Library containers, algorithms, coordinate compression, and GNU PBDS."),
    "03_mathematics": ("03. Mathematics", "Number theory, modular arithmetic, combinatorics, linear algebra, and advanced math."),
    "04_number_systems_and_bitmask": ("04. Number Systems and Bitmask", "Bitmasks, submask/supermask enumeration, SOS DP, Gray code, XOR basis, and Meet in the Middle."),
    "05_data_structures": ("05. Data Structures", "DSU, Fenwick, Segment Trees, Sparse Tables, Mo's Algorithm, Treaps, HLD, Centroid, Wavelet, Li Chao."),
    "06_graph_theory": ("06. Graph Theory", "Traversal, MST, shortest paths, SCC, bridges, LCA, Virtual Tree, Max Flow, MCMF, 2-SAT."),
    "07_dynamic_programming": ("07. Dynamic Programming", "Classic DP, Tree/Rerooting, Digit, Interval, Profile, and optimizations (D&C, Knuth, CHT, Li Chao)."),
    "08_string_algorithms": ("08. String Algorithms", "Hashing, KMP, Z, Manacher, Trie, Aho-Corasick, Suffix Array/LCP, Suffix Automaton, Lyndon/Booth."),
    "09_searching_and_sorting": ("09. Searching and Sorting", "Binary/Ternary search, Parallel Binary Search, Merge Sort inversions, and Radix Sort."),
    "10_greedy_algorithms": ("10. Greedy Algorithms", "Interval scheduling/covering, Huffman, Exchange Arguments, Two Pointers, Sliding Window, Sweep Line."),
    "11_computational_geometry": ("11. Computational Geometry", "2D primitives, intersections, polygons, Convex Hull, Rotating Calipers, Circles, Half-Plane Intersection."),
    "12_game_theory": ("12. Game Theory", "Nim, Mex, Grundy numbers, Sprague-Grundy theorem, and Game DP."),
    "13_advanced_techniques": ("13. Advanced Techniques", "Small-to-Large / DSU on Tree, Offline Dynamic Connectivity, Freivalds, and Sqrt tricks."),
    "14_interactive_problems": ("14. Interactive Problems", "Interactive protocol, output flushing, query handling, and local mock testing."),
    "15_debugging_and_testing": ("15. Debugging and Testing", "Debug pretty-printer, mt19937_64 generator, differential stress testing, and sanitizers."),
    "16_templates": ("16. Templates", "Ready-to-use contest, ICPC team, Graph, Math/ModInt, and Geometry starter templates."),
}


def main() -> None:
    for folder, (title, desc) in TITLES.items():
        p = ROOT / folder
        cpps = sorted(p.glob("*.cpp"))
        lines = [
            f"# {title}\n",
            f"{desc}\n",
            "\n## Implementations\n",
            "| File | Topic / Algorithm |",
            "|------|-------------------|",
        ]
        for f in cpps:
            txt = f.read_text(encoding="utf-8")
            m = re.search(r"(?:Algorithm|Topic|Template):\s*(.+)", txt)
            topic = m.group(1).strip() if m else f.stem
            lines.append(f"| [`{f.name}`]({f.name}) | {topic} |")
        lines.append("\n---\n[Back to Main README](../README.md)\n")
        (p / "README.md").write_text("\n".join(lines), encoding="utf-8")

    roadmap_path = ROOT / "ROADMAP.md"
    roadmap = roadmap_path.read_text(encoding="utf-8")
    existing = {f.name for f in ROOT.rglob("*.cpp")}

    def repl(m: re.Match) -> str:
        fname = m.group(1)
        return f"- [x] `{fname}`" if fname in existing else m.group(0)

    roadmap = re.sub(r"- \[ \] `([^`]+\.cpp)`", repl, roadmap)
    roadmap_path.write_text(roadmap, encoding="utf-8")
    print(f"Generated {len(TITLES)} folder READMEs and updated ROADMAP.md for {len(existing)} files.")


if __name__ == "__main__":
    main()
