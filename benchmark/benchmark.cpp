#include "../include/Order.h"
#include "../include/OrderBook.h"
#include <chrono>
#include <iostream>
#include <random>

int main() {
  OrderBook book;

  const int NUM_ORDERS = 1'000'000;

  // ── Random number setup ───────────────────────────────────────────────────
  std::mt19937 rng(42); // fixed seed — reproducible results
  std::uniform_int_distribution<int> side_dist(0, 1);
  std::uniform_real_distribution<double> price_dist(
      95.0, 105.0); // tight spread → lots of matches
  std::uniform_int_distribution<int> qty_dist(1, 100);

  // ── Pre-generate all orders ───────────────────────────────────────────────
  // Do this BEFORE starting the clock — we're benchmarking the book, not RNG
  std::vector<Order> orders;
  orders.reserve(NUM_ORDERS);

  for (int i = 1; i <= NUM_ORDERS; i++) {
    Side side = side_dist(rng) == 0 ? Side::BUY : Side::SELL;
    double price = static_cast<int>(price_dist(rng) * 2) / 2.0; // round to 0.5
    int qty = qty_dist(rng);
    orders.emplace_back(i, side, price, qty);
  }

  // ── Benchmark ─────────────────────────────────────────────────────────────
  std::cout << "Benchmarking " << NUM_ORDERS << " orders...\n";

  auto start = std::chrono::high_resolution_clock::now();

  for (auto &order : orders) {
    book.addOrder(order);
  }

  auto end = std::chrono::high_resolution_clock::now();

  // ── Results ───────────────────────────────────────────────────────────────
  double elapsed_ms =
      std::chrono::duration<double, std::milli>(end - start).count();
  double elapsed_s = elapsed_ms / 1000.0;
  double ops_per_s = NUM_ORDERS / elapsed_s;

  std::cout << "\n========== BENCHMARK RESULTS ==========\n";
  std::cout << "Orders processed : " << NUM_ORDERS << "\n";
  std::cout << "Trades executed  : " << book.getTradeCount() << "\n";
  std::cout << "Time elapsed     : " << elapsed_ms << " ms\n";
  std::cout << "Throughput       : " << static_cast<int>(ops_per_s)
            << " orders/sec\n";
  std::cout << "Latency (avg)    : " << (elapsed_ms * 1e6 / NUM_ORDERS)
            << " ns/order\n";
  std::cout << "=======================================\n";

  return 0;
}