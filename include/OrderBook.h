#ifndef ORDERBOOK_H
#define ORDERBOOK_H

#include "Order.h"
#include "Trade.h"
#include <map>           // std::map - sorted data structure for bid/ask books
#include <unordered_map> // for fast order lookup by ID
#include <vector> // std::vector - to store trades and orders at same price

class OrderBook {
private:
  // ── Bid Book (BUY orders) ────────────────────────────────────────
  // Sorted DESCENDING by price — highest bid at top
  // At same price, orders sorted by timestamp (oldest first)
  // map<price, map<timestamp, Order>>
  std::map<double, std::map<long long, Order>, std::greater<double>> bids;

  // ── Ask Book (SELL orders) ───────────────────────────────────────
  // Sorted ASCENDING by price — lowest ask at top
  // map<price, map<timestamp, Order>>
  std::map<double, std::map<long long, Order>> asks;

  // ── Order Lookup ─────────────────────────────────────────────────
  // Fast O(1) lookup of any order by ID
  std::unordered_map<int, Order *> order_lookup;

  // ── Trade History ────────────────────────────────────────────────
  std::vector<Trade> trades;

  // ── Counters ─────────────────────────────────────────────────────
  int next_trade_id = 1;

  // ── Private Methods ──────────────────────────────────────────────
  void matchOrders(); // core matching engine — called after every new order

public:
  // Add a new order to the book
  void addOrder(Order order);

  // Cancel an existing order by ID
  bool cancelOrder(int order_id);

  // Print current state of the order book
  void printBook() const;

  // Print all executed trades
  void printTrades() const;

  // Get best bid price (highest buy)
  double getBestBid() const;

  // Get best ask price (lowest sell)
  double getBestAsk() const;

  // Get total trades executed
  int getTradeCount() const;
};

#endif