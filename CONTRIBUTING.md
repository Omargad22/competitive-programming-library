# Contributing Guidelines

Thank you for contributing to the **Competitive Programming Library**!

## File & Naming Conventions

- Place every algorithm in its appropriate numbered category folder (`01_...` through `16_...`).
- Use `snake_case.cpp` descriptive filenames.
- Do not leave empty files, TODOs, or placeholders.

## Code Standards

1. **C++17 Standard:** All code must compile cleanly with:
   `g++ -std=c++17 -O2 -Wall -Wextra -Wshadow` (and `-std=c++20`).
2. **Headers:** Include only the standard headers you need (`<vector>`, `<algorithm>`, `<cassert>`, etc.). Do **not** use `#include <bits/stdc++.h>` outside `16_templates/`.
3. **Overflow Safety:** Use `long long` (or `__int128`) whenever products or sums may exceed 32-bit `int`.
4. **Documentation Header:** Every `.cpp` file must start with:
   ```cpp
   /*
       Algorithm: <Name>

       Description:
       <Concise explanation>

       When to Use:
       <Problem signals>

       Time Complexity: <Big-O>
       Space Complexity: <Big-O>

       Edge Cases & Notes:
       - <Indexing, bounds, overflow notes>

       Related: <Related files>
   */
   ```
5. **Self-Tests:** Include a `main()` function with `assert(...)` unit tests (and brute-force comparisons where applicable).

## Validation

Before committing, run:
```bash
python3 scripts/validate.py --std c++17
python3 scripts/validate.py --std c++20
```
Update the corresponding folder's `README.md` and `ROADMAP.md`.
