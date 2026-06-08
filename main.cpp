#include "include/Order.h"
#include "include/OrderBook.h"
#include <iostream>

int main() {
  OrderBook book;

  // ── Scenario 1: Basic Match ───────────────────────────────────────────────
  std::cout << "=== SCENARIO 1: Basic Match ===\n";
  book.addOrder(Order(1, Side::SELL, 500.0, 100));
  book.addOrder(Order(2, Side::BUY, 500.0, 100));
  book.printTrades();

  // ── Scenario 2: Partial Fill ──────────────────────────────────────────────
  std::cout << "=== SCENARIO 2: Partial Fill ===\n";
  book.addOrder(Order(3, Side::SELL, 200.0, 50));
  book.addOrder(Order(4, Side::BUY, 200.0, 30)); // buyer only wants 30
  book.printBook(); // seller still has 20 remaining

  // ── Scenario 3: Price Priority ────────────────────────────────────────────
  // Multiple sellers — lowest ask should match first
  std::cout << "=== SCENARIO 3: Price Priority ===\n";
  book.addOrder(Order(5, Side::SELL, 305.0, 100));
  book.addOrder(Order(6, Side::SELL, 300.0, 100)); // this should match first
  book.addOrder(Order(7, Side::SELL, 310.0, 100));
  book.addOrder(Order(8, Side::BUY, 310.0, 100)); // matches cheapest seller
  book.printTrades();

  // ── Scenario 4: Time Priority ─────────────────────────────────────────────
  // Two sellers at same price — oldest order should match first
  std::cout << "=== SCENARIO 4: Time Priority ===\n";
  book.addOrder(Order(9, Side::SELL, 400.0, 60));  // placed first
  book.addOrder(Order(10, Side::SELL, 400.0, 60)); // placed second
  book.addOrder(Order(11, Side::BUY, 400.0, 60));  // should match Order #9
  book.printTrades();

  // ── Scenario 5: Cancel Order ──────────────────────────────────────────────
  std::cout << "=== SCENARIO 5: Cancel ===\n";
  book.addOrder(Order(12, Side::SELL, 999.0, 200));
  book.printBook();
  book.cancelOrder(12);
  book.printBook(); // should be gone

  // ── Scenario 6: No Match (spread) ────────────────────────────────────────
  std::cout << "=== SCENARIO 6: No Match (spread exists) ===\n";
  book.addOrder(Order(13, Side::BUY, 450.0, 100));
  book.addOrder(Order(14, Side::SELL, 460.0, 100)); // ask > bid, no trade
  book.printBook();                                 // both should sit in book

  // ── Scenario 7: One buyer, multiple sellers ───────────────────────────────
  std::cout << "=== SCENARIO 7: One buyer sweeps multiple sellers ===\n";
  OrderBook book2;
  book2.addOrder(Order(1, Side::SELL, 100.0, 40));
  book2.addOrder(Order(2, Side::SELL, 100.0, 40));
  book2.addOrder(Order(3, Side::SELL, 101.0, 40));
  book2.addOrder(Order(4, Side::BUY, 105.0, 120)); // sweeps all three levels
  book2.printTrades();
  book2.printBook(); // should be empty

  std::cout << "Total trades in book1: " << book.getTradeCount() << "\n";
  std::cout << "Total trades in book2: " << book2.getTradeCount() << "\n";

  return 0;
}