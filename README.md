# SmartHire

An AI-powered recruitment and candidate ranking system written in C++ with hand-written data structures. It stores candidate profiles, matches them against job requirements, and ranks applicants with a weighted scoring model. It runs in the terminal and through a web interface.

## Features

- Add, update, delete and list candidates
- Search by ID, by skill, by experience range and by salary range
- Create jobs and rank the top K candidates for each
- Generate sample data and run built-in benchmarks
- Web interface on top of the C++ engine

## Data structures

| Structure | Used for | Cost |
|---|---|---|
| Dynamic array | Master list of all candidates | Append O(1) amortized |
| Hash table (ID) | Find a candidate by ID | O(1) average |
| Hash table (skill) | Find all candidates with a skill | O(1) average |
| AVL tree | Experience range search | O(log n) guaranteed |
| BST | Salary range search | O(log n) average |
| Max-heap | Top-K ranking for a job | Build O(n), pop O(log n) |

Each candidate is stored once, in the array. Every other structure stores only the array index, so there is a single source of truth and nothing breaks when the array grows.

## How ranking works

1. The skill hash table returns the candidates who have at least one required skill.
2. Each candidate gets a score out of 100: **skills 50, experience 30, education 20**, with partial credit when a requirement is only partly met.
3. A max-heap returns the top K. Ties are broken by more experience, then lower ID.

## Project structure

```
src/
  header.h             shared declarations
  implementation.cpp   data structures, scoring, benchmarks
  main.cpp             terminal menu and engine API mode
  server.py            bridge between the web page and the C++ engine
  web/index.html       web interface
```

## Build and run

Requires a C++ compiler (g++ or Visual Studio) and Python 3 for the web interface. Only `<iostream>` is used in the C++ code.

```
cd src
g++ main.cpp implementation.cpp -o smarthire
```

Terminal version:

```
./smarthire
```

Web version (the compiled `smarthire` must be in the same folder as `server.py`):

```
python server.py
```

Then open http://localhost:8000. Do not open `index.html` directly from the file system.

On Windows, run the terminal version with `.\smarthire.exe`. With Visual Studio, build from the Developer PowerShell with `cl /EHsc /Fe:smarthire.exe main.cpp implementation.cpp`.

## Benchmarks

Measured in comparisons, so results do not depend on the computer (menu option 13 or the Dashboard button).

| Test | Result |
|---|---|
| BST vs AVL, 3000 sorted keys | height 3000 vs 12 |
| Top 10 of 5000: full sort vs heap | 55,307 vs 9,641 comparisons |
| Find an ID: linear scan vs hash table | 2,500.5 vs 2.98 steps |

## Notes

- Names and skills cannot contain spaces. Skills are not case-sensitive.
- Data is kept in memory only and is lost when the program stops.
- The hash tables have a fixed size and the web interface runs locally.

## Team

- **Muhammad Ahmad Naeem**: helper functions, system layer, scoring, menu, web interface, documentation
- **Muhammad Riyan**: data models, dynamic array, hash tables, BST, AVL tree, heap, benchmarks
