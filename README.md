# HyperLogLog

A standalone C++17 implementation of **HyperLogLog (HLL)** for approximate distinct-element counting (`COUNT(DISTINCT)`), featuring both the classic MSB-based algorithm and a **Presto-inspired Sparse $\to$ Dense** layout.

## Project Structure

```text
.
├── include/
│   ├── hash.hpp         # 64-bit FNV-1a + SplitMix64 avalanche hash (hash_str)
│   ├── hll.hpp          # Standard HyperLogLog (MSB leftmost-1 rank)
│   └── presto_hll.hpp   # PrestoHLL (Sparse map -> 4-bit dense + 3-bit overflow)
├── src/
│   └── main.cpp         # Sparse-mode verification & 100k-key accuracy demo
├── LICENSE
└── README.md
```

## Implementations

### 1. Standard `HyperLogLog` ([include/hll.hpp](include/hll.hpp))
- Uses the top `b` MSBs of a 64-bit hash to select one of $m = 2^b$ `uint8_t` registers.
- Computes the 1-indexed position of the leftmost `1`-bit in the remaining `64 - b` bits (`__builtin_clzll`).
- Updates each register monotonically (`max`) and estimates cardinality via the harmonic mean formula:

$$\hat{E} = \left\lfloor \frac{0.79402 \cdot m^2}{\sum_{j=0}^{m-1} 2^{-R[j]}} \right\rfloor$$

### 2. `PrestoHLL` ([include/presto_hll.hpp](include/presto_hll.hpp))
- **Sparse Mode**: Starts with an `unordered_map<uint16_t, uint8_t>` storing only visited buckets (no upfront $m$-bucket allocation).
- **Automatic Promotion**: Converts to dense mode once `sparse_.size() >= m / 4`.
- **Dense Mode (4+3 Bit Split)**: Counts rightmost contiguous zeros from the LSB (`__builtin_ctzll`) in the lower `64 - b` bits and splits the 7-bit register value into:
  - Lower 4 bits (`0..15`) in `dense_`
  - Upper 3 bits in `overflow_` (allocated only when count $\ge 16$)

## Complexity

| Operation | `HyperLogLog` | `PrestoHLL` (Sparse) | `PrestoHLL` (Dense) |
| :--- | :--- | :--- | :--- |
| `add(key)` | $O(1)$ | $O(1)$ expected | $O(1)$ expected |
| `estimate()` | $O(m)$ | $O(\lvert\text{sparse}\rvert)$ | $O(m)$ |
| Standard Error | $\approx 1.04 / \sqrt{m}$ | $\approx 1.04 / \sqrt{m}$ | $\approx 1.04 / \sqrt{m}$ |

## Build & Run

Requires a C++17 compiler (GCC or Clang, using `__builtin_clzll` / `__builtin_ctzll`):

```bash
g++ -std=c++17 -O2 -Wall -Wextra -Iinclude src/main.cpp -o hll.out && ./hll.out
```

To run with AddressSanitizer and UndefinedBehaviorSanitizer enabled:

```bash
g++ -std=c++17 -g -O1 -Wall -Wextra -fsanitize=address,undefined -Iinclude src/main.cpp -o hll.out && ./hll.out
```

## License

See [LICENSE](LICENSE).
