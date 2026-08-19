# cpp-matching-engine

C++ order book and matching engine — personal learning project.

In-memory exchange-style matching with **price-time priority**, per-symbol books, and account position tracking.

---

## Overview

| Component | Description |
|-----------|-------------|
| **OrderBook** | Bids / asks, FIFO per price level, O(1) cancel via order index |
| **SymbolBook** | Thread-safe wrapper — one order book per instrument |
| **MatchingEngine** | Routes orders, generates IDs, applies fills to positions |
| **Position** | Net quantity, average entry, realized / unrealized PnL |

Built to explore low-latency data structures, C++20, mutex design, and exchange order flow.

---

## Architecture

```mermaid
flowchart TB
    MAIN["main.cpp<br/>(demo driver)"]

    subgraph ME["MatchingEngine"]
        BOOKS["books_<br/>map symbol → SymbolBook"]
        POS["positions_<br/>map account → Position"]
        OID["next_order_id<br/>(atomic)"]
    end

    subgraph SB["SymbolBook · per instrument"]
        MX["mutex"]
        OB["OrderBook"]
    end

    subgraph OBK["OrderBook"]
        BIDS["bids<br/>map Price → PriceLevel"]
        ASKS["asks<br/>map Price → PriceLevel"]
        IDX["orderIndex<br/>O(1) cancel"]
    end

    subgraph PL["PriceLevel"]
        Q["list Order<br/>FIFO queue"]
    end

    MAIN --> ME
    ME --> BOOKS
    BOOKS --> SB
    SB --> OB
    OB --> BIDS & ASKS & IDX
    BIDS --> PL
    ASKS --> PL
    OB -->|"fills"| POS
```

### Order flow

```mermaid
sequenceDiagram
    participant C as Client
    participant ME as MatchingEngine
    participant SB as SymbolBook
    participant OB as OrderBook
    participant P as Position

    C->>ME: add_order(symbol, order)
    ME->>SB: addOrder() [lock]
    SB->>OB: match or rest on book
    OB-->>ME: vector of Fill
    ME->>P: apply_fills_to_positions()
```

### Core types

| Type | File | Purpose |
|------|------|---------|
| `Order` | `order.hpp` | id, account, price, quantity, side |
| `Fill` | `order_book.hpp` | taker / maker ids, price, quantity |
| `PriceLevel` | `order.hpp` | FIFO queue at one price |
| `OrderLocation` | `order.hpp` | Iterator index for fast cancel |
| `Position` | `position.hpp` | Net qty, avg entry, PnL |

### Concurrency

| Mechanism | Scope |
|-----------|-------|
| `SymbolBook::mutex_` | One lock per instrument (order book) |
| `positions_mutex_` | Separate lock for account positions |
| `std::atomic<uint64_t>` | Thread-safe order ID generation |

### Known limitation

One `Position` per account (not per account + symbol). Valid for single-instrument demos; extend for multi-symbol portfolios.

---

## Project layout

```
.
├── main.cpp              # Demo: market orders, fills, PnL
├── matching_engine.hpp   # Top-level engine
├── matching_engine.cpp
├── symbol_book.hpp       # Per-symbol thread-safe wrapper
├── symbol_book.cpp
├── order_book.hpp        # Matching logic
├── order_book.cpp
├── order.hpp             # Order, Fill, PriceLevel
└── position.hpp          # Position & PnL tracking
```

---

## Build

Requirements: C++20 compiler (GCC / Clang).

```bash
g++ -std=c++20 -O2 -Wall \
  main.cpp \
  matching_engine.cpp \
  order_book.cpp \
  symbol_book.cpp \
  -o matching_engine

./matching_engine
```

---

## Author

**[Javier AS](https://github.com/DevJProd)** — Telecommunications Engineering (ETSIT UMA), embedded & electronic systems background. Focus on C/C++, Rust, and systems programming.
