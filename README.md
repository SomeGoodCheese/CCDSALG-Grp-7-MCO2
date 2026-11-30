# MCO2 – Spire Map Traversal

CCDSALG | Term 1, AY 2026–2027

This C program generates a map with 8 columns and 12 floors. It uses Depth-First Search (DFS) and Breadth-First Search (BFS) to find routes from an Enemy room on floor 1 to a Rest room on floor 12.

## Group Members

**Section:** S40B

| Member name | Contribution |
| --- | --- |
| Ethan Gadin | [Work completed] |
| John Emmanuel Mamaril | [Work completed] |
| Miguel Pedraja | [Work completed] |

## How to Compile and Run in Windows CMD

1. Extract the project ZIP.
2. Open the folder containing `main.c`, `map.c`, `search.c`, and `spire.h`.
3. Type `cmd` in File Explorer’s address bar and press Enter.
4. With GCC installed, compile the program using this command.

```cmd
gcc -Wall main.c map.c search.c -o spire.exe
```

Run the standard map:

```cmd
spire.exe 42
```

Run the bonus map:

```cmd
spire.exe 42 bonus
```

`42` is the random seed. Change it to try a different map, or run `spire.exe` by itself to generate a standard map using the current time as the seed.

## Expected Output

The program prints a room table, an adjacency matrix, and an adjacency list. The room table uses `E` for Enemy, `?` for Mystery, `T` for Treasure, `R` for Rest, `M` for Merchant, and `.` for an empty position.

DFS and BFS each print a complete route, its score, and its average search time in microseconds for each goal.

| Route | Goal |
| --- | --- |
| Most treasure | Visit the most Treasure rooms. |
| Most mystery | Visit the most Mystery rooms. |
| Safest | Visit the fewest Enemy rooms. |
| Most dangerous | Visit the most Enemy rooms. |

The starting Enemy counts toward the safest and most dangerous route scores. In bonus mode, all edge weights on the map add up to 18. The program also finds the route with the lowest total edge weight.

## Project Files

| File | Purpose |
| --- | --- |
| `main.c` | Reads the seed and mode, runs the searches, and prints routes and timings. |
| `map.c` | Generates rooms and edges, prints the map, and calculates bonus weights. |
| `search.c` | Implements DFS, BFS, and route scoring. |
| `spire.h` | Contains shared settings, structures, and function declarations. |
| `MCO2_Report.docx` | Contains the results, runtime comparison, contribution table, and source code. |
| `samples/standard_42.txt` | Shows a complete standard run. |
| `samples/bonus_42.txt` | Shows a complete bonus run. |

The included samples were generated on Linux. A Windows build can produce a different map with the same seed because C libraries can use different random-number sequences.
