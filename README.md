# cpp-matching-engine

C++ order book and matching engine — personal learning project.

## Overview

In-memory matching engine with:

- **Order book** — price-time priority
- **Symbol books** — one book per instrument
- **Matching engine** — order routing, fills, cancellations
- **Position tracking** — realized / unrealized PnL (simplified model)

Built to explore low-latency data structures, C++20, and exchange-style order flow.

## Status

🚧 Work in progress — core headers and implementation landing soon.

## Stack

- C++20
- `std::map` / custom book structures
- Thread-safe components where needed

## Build

```bash
# CMake setup coming in next commit
g++ -std=c++20 -O2 main.cpp matching_engine.cpp order_book.cpp symbol_book.cpp -o matching_engine
```

## Author

[Javier AS](https://github.com/DevJProd) — telecom & embedded background, systems programming.
