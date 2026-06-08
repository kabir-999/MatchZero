#include "../include/OrderBook.h"
#include <iomanip>
#include <iostream>

void OrderBook::addOrder(Order order) {
  if (order.side == Side::BUY) {
    bids[order.price][order.timestamp] = order;
    order_lookup[order.id] = &bids[order.price][order.timestamp];
  } else {
    asks[order.price][order.timestamp] = order;
    order_lookup[order.id] = &asks[order.price][order.timestamp];
  }
  matchOrders();
}

void OrderBook::matchOrders() {
  while (!bids.empty() && !asks.empty()) {
    auto &best_bid_level = bids.begin()->second;
    auto &best_bid = best_bid_level.begin()->second;

    auto &best_ask_level = asks.begin()->second;
    auto &best_ask = best_ask_level.begin()->second;

    if (best_bid.price < best_ask.price)
      break;

    int trade_qty = std::min(best_bid.remaining, best_ask.remaining);
    double trade_price = best_ask.price;

    Trade trade(next_trade_id++, best_bid.id, best_ask.id, trade_price,
                trade_qty);
    trades.push_back(trade);

    best_bid.fill(trade_qty);
    best_ask.fill(trade_qty);

    if (best_bid.isFilled()) {
      order_lookup.erase(best_bid.id);
      best_bid_level.erase(best_bid_level.begin());
      if (best_bid_level.empty())
        bids.erase(bids.begin());
    }

    if (best_ask.isFilled()) {
      order_lookup.erase(best_ask.id);
      best_ask_level.erase(best_ask_level.begin());
      if (best_ask_level.empty())
        asks.erase(asks.begin());
    }
  }
}

bool OrderBook::cancelOrder(int order_id) {
  auto it = order_lookup.find(order_id);
  if (it == order_lookup.end()) {
    std::cout << "Order #" << order_id << " not found\n";
    return false;
  }
  Order *o = it->second;
  if (o->side == Side::BUY) {
    bids[o->price].erase(o->timestamp);
    if (bids[o->price].empty())
      bids.erase(o->price);
  } else {
    asks[o->price].erase(o->timestamp);
    if (asks[o->price].empty())
      asks.erase(o->price);
  }
  order_lookup.erase(it);
  std::cout << "Cancelled Order #" << order_id << "\n";
  return true;
}

void OrderBook::printBook() const {
  std::cout << "\n========== ORDER BOOK ==========\n";
  std::cout << "--- ASKS (SELL) ---\n";
  for (auto it = asks.rbegin(); it != asks.rend(); ++it) {
    for (auto &[ts, order] : it->second) {
      std::cout << "  SELL " << std::setw(6) << order.remaining << " @ Rs."
                << it->first << "\n";
    }
  }
  std::cout << "------- SPREAD -------\n";
  std::cout << "--- BIDS (BUY) ---\n";
  for (auto &[price, level] : bids) {
    for (auto &[ts, order] : level) {
      std::cout << "  BUY  " << std::setw(6) << order.remaining << " @ Rs."
                << price << "\n";
    }
  }
  std::cout << "================================\n\n";
}

void OrderBook::printTrades() const {
  std::cout << "\n========== TRADE HISTORY ==========\n";
  if (trades.empty())
    std::cout << "No trades executed yet\n";
  for (const auto &trade : trades)
    trade.print();
  std::cout << "===================================\n\n";
}

double OrderBook::getBestBid() const {
  return bids.empty() ? 0.0 : bids.begin()->first;
}

double OrderBook::getBestAsk() const {
  return asks.empty() ? 0.0 : asks.begin()->first;
}

int OrderBook::getTradeCount() const { return trades.size(); }