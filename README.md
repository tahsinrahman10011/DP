# Digit-Sum Counting using Dynamic Programming (Tabulation)

A C program that counts how many IDs in the range `[L, R]` have a digit sum equal to `S`, without checking each ID individually.

**Constraints:** `1 ≤ L ≤ R ≤ 10^9`, `1 ≤ S ≤ 81`

---

## Files

```
.
├── digit_sum.c
├── input.txt
└── README.md
```

## Input format

`input.txt` has a single line with three integers:

```
L R S
```

## Approach

Let `f(N, S)` be the number of integers in `[0, N]` with digit sum `S`. The answer is:

```
f(R, S) - f(L-1, S)
```

**Step 1: Build the table.** `ways[i][s]` is the number of digit strings of length `i` (leading zeros allowed) with digit sum `s`.

- `ways[0][0] = 1`
- `ways[i][s] = Σ ways[i-1][s-d]` for `d = 0..9`, where `s-d ≥ 0`

**Step 2: Count numbers ≤ N.** Walk the digits of `N` from the most significant. At each position, for every digit `d` smaller than the current digit, add `ways[remaining][S - prefix - d]`. Add 1 at the end if `N` itself has digit sum `S`.

## Examples

| Input | Output | Explanation |
|---|---|---|
| `1 30 5` | `Count: 3` | IDs: 5, 14, 23 |
| `10 50 4` | `Count: 4` | IDs: 13, 22, 31, 40 |

## Tabulation vs Memoization

| Aspect | Tabulation | Memoization |
|---|---|---|
| Direction | Bottom-up (iterative) | Top-down (recursive) |
| States evaluated | All `(i, s)` pairs (about 910), including unreachable ones | Only reachable states |
| Time complexity | O(D · S · 10) | O(D · S · 10) worst case, often less due to pruning |
| Space complexity | O(D · S) | O(D · S) + O(D) recursion stack |
| Overhead | No function calls, cache-friendly | Function-call overhead |
| Ease of coding | Needs the correct evaluation order | Natural recursive formulation |

### Changes needed to use memoization

1. Replace the loops with a recursive `solve(pos, sum, tight)`.
2. Add a `memo` array initialised to `-1`.
3. Add a `tight` flag and cache only non-tight states.
4. Prune when `sum > S`, and run once for `R` and once for `L-1`.
5. Reset the memo for each bound, because `pos` depends on the number of digits.

## Compile and run

```bash
gcc digit_sum.c -o digit_sum
./digit_sum
```

## Complexity

- **Time:** O(D · S · 10), effectively constant for `R ≤ 10^9` (D = 10 digits)
- **Space:** O(D · S)
