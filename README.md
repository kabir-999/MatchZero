# MatchZero — Low-Latency Order Matching Engine

A high-throughput limit order matching engine written in C++17, implementing price-time priority matching used in real financial exchanges.

**9.6M orders/second | ~104ns average latency | Single-threaded**

---

## What It Does

MatchZero simulates the core component of a stock exchange — the order book. When a buyer and seller agree on a price, the engine automatically executes a trade. It handles:

- Limit orders (buy and sell)
- Partial fills — a 100-share buyer can match against multiple smaller sellers
- Price-time priority — best price first, oldest order first at the same price
- Order cancellation
- Full trade history

---

## Project Structure

```
MatchZero/
├── include/
│   ├── Order.h          # Order class — id, side, price, quantity, timestamp
│   ├── OrderBook.h      # Core matching engine — bid/ask books, trade execution
│   └── Trade.h          # Trade class — records every executed match
├── src/
│   ├── Order.cpp
│   ├── OrderBook.cpp    # matchOrders() — the heart of the engine
│   └── Trade.cpp
├── benchmark/
│   └── benchmark.cpp    # 1M order throughput test
├── tests/
│   └── test_orderbook.cpp
└── main.cpp             # Scenarios: basic match, partial fill, cancel, sweep
```

---

## Core Data Structure

```cpp
// Bid book — highest price first (descending)
std::map<double, std::map<long long, Order>, std::greater<double>> bids;

// Ask book — lowest price first (ascending)
std::map<double, std::map<long long, Order>> asks;
```

The nested map gives price-time priority automatically:
- **Outer map** — sorted by price (best price always at `begin()`)
- **Inner map** — sorted by timestamp at the same price (oldest order first)
- **Matching** — O(log n) insert, O(1) best bid/ask lookup

---

## Matching Logic

```
while best_bid.price >= best_ask.price:
    trade_qty  = min(bid.remaining, ask.remaining)
    trade_price = ask.price          ← maker gets their price
    fill both orders
    remove fully filled orders from book
```

---

## Build & Run

**Requirements:** C++17, g++ or clang++

```bash
# Clone
git clone https://github.com/yourusername/matchzero
cd matchzero

# Build main simulation
g++ -std=c++17 -O2 -o orderbook main.cpp src/Order.cpp src/OrderBook.cpp src/Trade.cpp
./orderbook

# Build & run benchmark
g++ -std=c++17 -O3 -o benchmark_run benchmark/benchmark.cpp src/Order.cpp src/OrderBook.cpp src/Trade.cpp
./benchmark_run
```

---

## Benchmark Results

Tested on Apple M-series, single thread, 1M randomized limit orders with prices in a tight ₹95–₹105 band to simulate realistic exchange conditions.

```
Orders processed : 1,000,000
Trades executed  : 791,415  (79% match rate)
Time elapsed     : 103.7 ms
Throughput       : 9,640,970 orders/sec
Latency (avg)    : ~104 ns/order
```

---

## Scenarios (main.cpp)

| Scenario | Tests |
|---|---|
| Basic match | Full fill when bid == ask |
| Partial fill | Buyer gets 30 of 50 available shares |
| Price priority | Cheapest seller matches first |
| Time priority | Oldest order at same price matches first |
| Cancel | Order removed from book before matching |
| No match | Spread exists, book holds both sides |
| Sweep | One buyer clears multiple price levels |

---

## Sample Output

```
=== SCENARIO 7: One buyer sweeps multiple sellers ===
  Adding: [Order #1] SELL 40 shares @ Rs.100.0
  Adding: [Order #2] SELL 40 shares @ Rs.100.0
  Adding: [Order #3] SELL 40 shares @ Rs.101.0
  Adding: [Order #4] BUY 120 shares @ Rs.105.0
    TRADE #1 | Buy #4 x Sell #1 | 40 shares @ Rs.100.0
    TRADE #2 | Buy #4 x Sell #2 | 40 shares @ Rs.100.0
    TRADE #3 | Buy #4 x Sell #3 | 40 shares @ Rs.101.0
```

---

## Known Limitations & Future Work

- `cancelOrder()` is O(n) — a production system would use the `order_lookup` map for O(1) cancel
- No market orders — only limit orders supported
- Single-threaded — real exchanges use lock-free queues per instrument
- No persistence — order book resets on restart

---

## Concepts Demonstrated

- Price-time priority matching (FIFO within price level)
- STL containers: `std::map`, `std::unordered_map`, `std::vector`
- Move semantics and efficient object management in C++17
- Benchmark-driven development — measuring real throughput, not theoretical
- Domain-optimized data structures for financial systems
