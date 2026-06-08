#include "../include/OrderBook.h"
#include <iomanip> // for std::setw — formatted printing
#include <iostream>

// ── Add Order ───────────────────────────────────────────────────────────────
void OrderBook::addOrder(Order order) {
  // std::cout << "Adding: ";
  // order.print();

  if (order.side == Side::BUY) {
    // Insert into bid book at this price level and timestamp
    bids[order.price][order.timestamp] = order;
  } else {
    // Insert into ask book at this price level and timestamp
    asks[order.price][order.timestamp] = order;
  }

  // Try to match after every new order
  matchOrders();
}

// ── Core Matching Engine ─────────────────────────────────────────────────────
void OrderBook::matchOrders() {
  // Keep matching as long as there are both bids and asks
  while (!bids.empty() && !asks.empty()) {

    // Get best bid — highest buy price (first element, descending map)
    auto &best_bid_level = bids.begin()->second;
    auto &best_bid = best_bid_level.begin()->second;

    // Get best ask — lowest sell price (first element, ascending map)
    auto &best_ask_level = asks.begin()->second;
    auto &best_ask = best_ask_level.begin()->second;

    // No match possible if best bid < best ask
    // e.g. buyer wants ₹499 but seller wants ₹500 — no deal
    if (best_bid.price < best_ask.price) {
      break;
    }

    // ── Match found! ─────────────────────────────────────────────
    // Trade quantity = minimum of both remaining quantities
    // e.g. buyer wants 100, seller has 60 → trade 60, buyer still needs 40
    int trade_qty = std::min(best_bid.remaining, best_ask.remaining);

    // Trade executes at the SELL order's price (maker gets their price)
    double trade_price = best_ask.price;

    // Record the trade
    Trade trade(next_trade_id++, best_bid.id, best_ask.id, trade_price,
                trade_qty);
    // trade.print();
    trades.push_back(trade);

    // Fill both orders by trade quantity
    best_bid.fill(trade_qty);
    best_ask.fill(trade_qty);

    // Remove completely filled orders from the book
    if (best_bid.isFilled()) {
      best_bid_level.erase(best_bid_level.begin());
      if (best_bid_level.empty()) {
        bids.erase(bids.begin());
      }
    }

    if (best_ask.isFilled()) {
      best_ask_level.erase(best_ask_level.begin());
      if (best_ask_level.empty()) {
        asks.erase(asks.begin());
      }
    }
  }
}

// ── Cancel Order ─────────────────────────────────────────────────────────────
bool OrderBook::cancelOrder(int order_id) {
  // Search bids
  for (auto &[price, level] : bids) {
    for (auto &[ts, order] : level) {
      if (order.id == order_id) {
        level.erase(ts);
        if (level.empty())
          bids.erase(price);
        std::cout << "Cancelled Order #" << order_id << "\n";
        return true;
      }
    }
  }

  // Search asks
  for (auto &[price, level] : asks) {
    for (auto &[ts, order] : level) {
      if (order.id == order_id) {
        level.erase(ts);
        if (level.empty())
          asks.erase(price);
        std::cout << "Cancelled Order #" << order_id << "\n";
        return true;
      }
    }
  }

  std::cout << "Order #" << order_id << " not found\n";
  return false;
}

// ── Print Order Book
// ──────────────────────────────────────────────────────────
void OrderBook::printBook() const {
  std::cout << "\n========== ORDER BOOK ==========\n";
  std::cout << "--- ASKS (SELL) ---\n";

  // Print asks in reverse so lowest ask is closest to center
  for (auto it = asks.rbegin(); it != asks.rend(); ++it) {
    for (auto &[ts, order] : it->second) {
      std::cout << "  SELL " << std::setw(6) << order.remaining << " @ ₹"
                << it->first << "\n";
    }
  }

  std::cout << "------- SPREAD -------\n";

  // Print bids — highest first (already descending)
  std::cout << "--- BIDS (BUY) ---\n";
  for (auto &[price, level] : bids) {
    for (auto &[ts, order] : level) {
      std::cout << "  BUY  " << std::setw(6) << order.remaining << " @ ₹"
                << price << "\n";
    }
  }
  std::cout << "================================\n\n";
}

// ── Print Trades
// ──────────────────────────────────────────────────────────────
void OrderBook::printTrades() const {
  std::cout << "\n========== TRADE HISTORY ==========\n";
  if (trades.empty()) {
    std::cout << "No trades executed yet\n";
  }
  for (const auto &trade : trades) {
    trade.print();
  }
  std::cout << "===================================\n\n";
}

// ── Getters
// ───────────────────────────────────────────────────────────────────
double OrderBook::getBestBid() const {
  if (bids.empty())
    return 0.0;
  return bids.begin()->first;
}

double OrderBook::getBestAsk() const {
  if (asks.empty())
    return 0.0;
  return asks.begin()->first;
}

int OrderBook::getTradeCount() const { return trades.size(); }