# my_bsq (Biggest SQuare)

`my_bsq` finds the biggest square without any obstacle in a map, and prints the map with this square filled with `x`.

## Build

```bash
make
```

| Command | Effect |
|---|---|
| `make` | Build `my_bsq` |
| `make clean` | Remove the object files |
| `make fclean` | Remove the object files and the program |
| `make re` | Rebuild everything |

## Usage

```bash
./my_bsq map.txt
```

### Map format

- The first line is the number of lines of the map, and nothing else.
- The other lines only contain `.` (empty) and `o` (obstacle).
- All the lines have the same length and end with a newline.

### Example

`map.txt`:

```
5
.....
.o...
.....
.o...
o...o
```

Output:

```
..xxx
.oxxx
..xxx
.o...
o...o
```

If several squares have the same size, the program keeps the highest one, then the one furthest to the left.

### Errors

If the file is missing, empty or invalid, the program prints no map and returns a non-zero exit code.

## How it works

The program uses dynamic programming. For each cell, it computes the size of the biggest square whose bottom-right corner is that cell:

- an obstacle is `0`;
- an empty cell on the first line or the first column is `1`;
- any other empty cell is `min(up, left, up-left) + 1`.

For the example above:

```
1 1 1 1 1
1 0 1 2 2
1 1 1 2 3
1 0 1 2 3
0 1 1 2 0
```

The first biggest value (`3`) gives the size of the square and its bottom-right corner. Each cell is computed only once, so the time and the memory used are proportional to the size of the map.

## Files

| File | Content |
|---|---|
| `src/main.c` | Entry point |
| `src/bsq.c` | Reading, validation, algorithm and display |
| `src/utils.c` | Small helper functions |
| `include/include.h` | Structures and prototypes |
