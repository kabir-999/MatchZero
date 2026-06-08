#include "../include/Order.h"
#include <chrono>
#include <iostream>

// Constructor
Order::Order(int id, Side side, double price, int quantity)
    : id(id), side(side), price(price), quantity(quantity),
      remaining(quantity), // starts fully unfilled
      status(OrderStatus::PENDING) {

  // capture current time in nanoseconds
  // this is what determines priority when two orders have same price
  timestamp = std::chrono::duration_cast<std::chrono::nanoseconds>(
                  std::chrono::high_resolution_clock::now().time_since_epoch())
                  .count();
}

// Returns true if order is completely filled
bool Order::isFilled() const { return remaining == 0; }

// Reduce remaining quantity when a trade executes
void Order::fill(int amount) {
  remaining -= amount;
  if (remaining == 0) {
    status = OrderStatus::FILLED;
  }
}

std::string Order::sideToString() const {
  return side == Side::BUY ? "BUY" : "SELL";
}

std::string Order::statusToString() const {
  switch (status) {
  case OrderStatus::PENDING:
    return "PENDING";
  case OrderStatus::FILLED:
    return "FILLED";
  case OrderStatus::CANCELLED:
    return "CANCELLED";
  default:
    return "UNKNOWN";
  }
}

void Order::print() const {
  std::cout << "[Order #" << id << "] " << sideToString() << " " << quantity
            << " shares @ ₹" << price << " | "
            << "Remaining: " << remaining << " | " << statusToString() << "\n";
}