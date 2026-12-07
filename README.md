# Integer Statistics Across Three Paradigms

This assignment calculates mean, median, and all tied modes for a nonempty sequence of integers in C, OCaml, and Python. Each program accepts integers as command-line arguments.

## Run

- Python: `python statistics.py 4 1 2 2 5`
- C: `gcc -std=c11 -Wall -Wextra -pedantic statistics.c -o statistics` then `./statistics 4 1 2 2 5`
- OCaml: `ocamlc -o statistics statistics.ml` then `./statistics 4 1 2 2 5`

For the sample input, the output is:

```
Mean: 2.80
Median: 2.00
Mode: 2
```

An even-sized list reports the arithmetic mean of the two middle values. When several values tie for highest frequency, every mode is printed in ascending order. Empty input is rejected.

## Repository

GitHub URL: https://github.com/AmarUC/integer-statistics-paradigms (publication pending).
