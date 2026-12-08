*This activity has been created as part of the 42 curriculum by hkhasawn, salkhaso.*

# Push_swap

## Description

Push_swap is an algorithmic project focused on sorting integers using two stacks (`a` and `b`) and a restricted set of allowed operations.

The goal of the program is to generate the smallest possible sequence of Push_swap operations that sorts the given integers in ascending order (smallest number on top of stack `a`).

The project enforces strict algorithmic complexity analysis using the **Push_swap operation model**, not classical array complexity.

---

## Instructions

### Compilation

```bash
make
```

### Usage

```bash
./push_swap [--simple | --medium | --complex | --adaptive] [--bench] <integers>
```

**Strategy flags (optional):**

| Flag | Algorithm | Complexity |
|------|-----------|------------|
| `--simple` | Selection sort adaptation | O(n²) |
| `--medium` | Chunk-based sorting | O(n√n) |
| `--complex` | Radix sort (LSD bit-by-bit) | O(n log n) |
| `--adaptive` | Auto-selects based on disorder *(default)* | varies |

**Other flags:**

- `--bench` — Prints benchmark metrics to `stderr` after sorting (disorder %, strategy, total ops, per-op counts).

**Examples:**

```bash
# Sort a list (adaptive by default)
./push_swap 3 1 4 1 5 9 2 6

# Force a specific strategy
./push_swap --simple 5 4 3 2 1
./push_swap --medium 42 17 99 3 56
./push_swap --complex 8 1 7 2 6 3 5 4

# Benchmark mode
./push_swap --bench --adaptive 4 67 3 87 23 2> bench.txt

# Verify correctness with checker
ARG="4 67 3 87 23"
./push_swap $ARG | ./checker_linux $ARG

# Count operations
ARG="4 67 3 87 23"
./push_swap --adaptive $ARG | wc -l

# Large input benchmark
shuf -i 0-9999 -n 500 > args.txt
./push_swap $(cat args.txt) | wc -l
```

### Error Handling

The program prints `Error` to `stderr` and exits on:
- Non-integer arguments
- Integers outside the 32-bit signed range
- Duplicate values

```bash
./push_swap abc        # Error
./push_swap 1 2 1      # Error
./push_swap 9999999999 # Error
```

### Cleanup

```bash
make clean    # Remove object files
make fclean   # Remove object files and binary
make re       # Recompile from scratch
```

---

## Algorithm Design

### Disorder Metric

Before any sorting begins, the program computes a **disorder score** between `0.0` and `1.0`:

```
disorder = (number of inverted pairs) / (total pairs)
```

An inverted pair is any `(i, j)` where `i < j` but `a[i] > a[j]`. A disorder of `0` means fully sorted; `1` means fully reversed.

This metric is computed in O(n²) time and used by the adaptive algorithm to select the most appropriate strategy.

---

### Strategy 1 — Simple (O(n²))

**Implementation:** `simple.c` — Selection sort adaptation.

**How it works:**
1. Assign a rank index to each element (0 = smallest, n-1 = largest).
2. Repeatedly find the minimum element in stack `a` and rotate it to the top (using `ra` or `rra`, whichever is shorter).
3. Push it to stack `b` with `pb`.
4. After all elements are in `b`, push them all back to `a` with `pa`.

**Complexity:** Each of the `n` elements requires up to `n/2` rotations to reach the top → **O(n²)** operations.

**Best for:** Very small inputs (≤ 5 elements) or nearly sorted inputs with low disorder.

---

### Strategy 2 — Medium (O(n√n))

**Implementation:** `medium.c` — Chunk-based sorting.

**How it works:**
1. Assign rank indices to all elements.
2. Divide the index space into chunks of size `√n` (20 for n≤100, 45 for n≤500).
3. Push elements from `a` to `b` in chunks. Within each chunk, elements with a rank in the lower half are rotated to the bottom of `b` (`rb`), keeping larger-ranked elements on top.
4. Return elements from `b` to `a` in descending rank order using `rb`/`rrb` to position the target, then `pa`.

**Complexity:** ~`√n` chunks × ~`n` operations per chunk → **O(n√n)** operations.

**Threshold justification:** Chunk size of 20 (for 100 elements) and 45 (for 500 elements) was empirically tuned to stay within the benchmark targets (< 700 ops for 100 elements, < 5500 for 500 elements).

---

### Strategy 3 — Complex (O(n log n))

**Implementation:** `complex.c` — LSD Radix sort using bit manipulation.

**How it works:**
1. Assign rank indices (0 to n-1) to all elements.
2. Iterate over each bit position (from LSB to MSB, up to `log₂(n)` bits).
3. For each bit: scan all elements in `a`. If the current bit is `1`, rotate the element to the back (`ra`). If the bit is `0`, push it to `b` (`pb`).
4. After processing each bit, push all elements from `b` back to `a` (`pa`).
5. Repeat until fully sorted.

**Complexity:** `log₂(n)` passes × `n` operations per pass → **O(n log n)** operations.

**Space complexity:** O(n) — stack `b` holds at most `n` elements at a time.

---

### Strategy 4 — Adaptive (learner's design)

**Implementation:** `adaptive.c`

The adaptive strategy measures disorder **before** any moves and delegates to the most efficient algorithm for the detected regime:

| Disorder | Regime | Method Used | Complexity |
|----------|--------|-------------|------------|
| < 0.2 | Low | `simple_sort` | O(n) effective* |
| 0.2 – 0.5 | Medium | `medium_sort` | O(n√n) |
| ≥ 0.5 | High | `complex_sort` | O(n log n) |

*When disorder is very low (< 0.2), only a few elements are out of place. The selection sort's inner loop terminates quickly because most elements are already near their correct position, yielding near-linear behavior in practice.

**Special case:** For inputs of 5 elements or fewer, `simple_sort` is always used regardless of disorder, since the overhead of more complex algorithms is never justified at that scale.

**Threshold rationale:**
- `0.2` — Below this, fewer than 20% of pairs are inverted; the stack is nearly sorted and simple rotations suffice.
- `0.5` — Above this, the disorder is essentially random and requires a full O(n log n) approach. The medium algorithm handles the middle ground efficiently.

---

## Performance Benchmarks

| Input Size | Minimum (pass) | Good | Excellent |
|------------|---------------|------|-----------|
| 100 numbers | < 2000 ops | < 1500 ops | < 700 ops |
| 500 numbers | < 12000 ops | < 8000 ops | < 5500 ops |

---

## Contributions

| Login | Contributions |
|-------|--------------|
| **hkhasawn** | Project architecture, stack operations (`original_ops.c`, `rotate_ops.c`, `rev_ops.c`, `swap_ops.c`, `push_ops.c`), parsing (`parsing_numbers.c`, `ft_split.c`), disorder metric (`disorder.c`), benchmark mode (`bench.c`), adaptive strategy (`adaptive.c`), utilities (`Utils.c`), main entry point (`main.c`) |
| **salkhaso** | Sorting algorithms (`simple.c`, `medium.c`, `complex.c`), index assignment (`assign_index.c`), stack core (`stack.c`), flag parsing (`parse_flags.c`) |

Both learners contributed to code review, testing, and algorithm design decisions throughout the project.

---

## Resources

