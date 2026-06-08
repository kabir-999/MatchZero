#include "../include/Trade.h"
#include <chrono>
#include <iostream>

// Constructor
Trade::Trade(int trade_id, int buy_order_id, int sell_order_id, double price,
             int quantity)
    : trade_id(trade_id), buy_order_id(buy_order_id),
      sell_order_id(sell_order_id), price(price), quantity(quantity) {

  // capture trade execution time
  timestamp = std::chrono::duration_cast<std::chrono::nanoseconds>(
                  std::chrono::high_resolution_clock::now().time_since_epoch())
                  .count();
}

void Trade::print() const {
  std::cout << "✓ TRADE #" << trade_id << " | Buy Order #" << buy_order_id
            << " matched Sell Order #" << sell_order_id << " | " << quantity
            << " shares @ ₹" << price << "\n";
}