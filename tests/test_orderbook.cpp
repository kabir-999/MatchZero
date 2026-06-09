#include "../include/OrderBook.h"
#include <cassert>
#include <iostream>

void test_basic_match() {
  OrderBook book;
  book.addOrder(Order(1, Side::SELL, 100.0, 50));
  book.addOrder(Order(2, Side::BUY, 100.0, 50));
  assert(book.getTradeCount() == 1);
  std::cout << "PASS: basic_match\n";
}

void test_partial_fill() {
  OrderBook book;
  book.addOrder(Order(1, Side::SELL, 100.0, 50));
  book.addOrder(Order(2, Side::BUY, 100.0, 30));
  assert(book.getTradeCount() == 1);
  assert(book.getBestAsk() == 100.0); // 20 shares still resting
  std::cout << "PASS: partial_fill\n";
}

void test_no_match() {
  OrderBook book;
  book.addOrder(Order(1, Side::BUY, 99.0, 50));
  book.addOrder(Order(2, Side::SELL, 100.0, 50));
  assert(book.getTradeCount() == 0);
  assert(book.getBestBid() == 99.0);
  assert(book.getBestAsk() == 100.0);
  std::cout << "PASS: no_match\n";
}

void test_price_priority() {
  OrderBook book;
  book.addOrder(Order(1, Side::SELL, 101.0, 50));
  book.addOrder(Order(2, Side::SELL, 100.0, 50)); // cheaper, should match first
  book.addOrder(Order(3, Side::BUY, 105.0, 50));
  assert(book.getTradeCount() == 1);
  assert(book.getBestAsk() == 101.0); // 100 is gone, 101 remains
  std::cout << "PASS: price_priority\n";
}

void test_cancel() {
  OrderBook book;
  book.addOrder(Order(1, Side::SELL, 100.0, 50));
  book.cancelOrder(1);
  assert(book.getBestAsk() == 0.0); // book empty
  assert(book.getTradeCount() == 0);
  std::cout << "PASS: cancel\n";
}

void test_sweep() {
  OrderBook book;
  book.addOrder(Order(1, Side::SELL, 100.0, 30));
  book.addOrder(Order(2, Side::SELL, 101.0, 30));
  book.addOrder(Order(3, Side::BUY, 105.0, 60)); // sweeps both
  assert(book.getTradeCount() == 2);
  assert(book.getBestAsk() == 0.0); // ask side cleared
  std::cout << "PASS: sweep\n";
}

int main() {
  test_basic_match();
  test_partial_fill();
  test_no_match();
  test_price_priority();
  test_cancel();
  test_sweep();
  std::cout << "\nAll tests passed.\n";
  return 0;
}