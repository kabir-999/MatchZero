#ifndef TRADE_H
#define TRADE_H

#include "Order.h" // Trade references Order

class Trade {
public:
  // ── Member variables ────────────────────────────────────────────
  int trade_id;        // unique trade ID
  int buy_order_id;    // ID of the buy order that matched
  int sell_order_id;   // ID of the sell order that matched
  double price;        // price at which trade executed
  int quantity;        // how many shares were traded
  long long timestamp; // when the trade happened

  // ── Constructor ─────────────────────────────────────────────────
  Trade(int trade_id, int buy_order_id, int sell_order_id, double price,
        int quantity);

  // ── Methods ─────────────────────────────────────────────────────
  void print() const; // print trade details
};

#endif