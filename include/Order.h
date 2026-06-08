#ifndef ORDER_H
#define ORDER_H

#include <chrono>
#include <string>

enum class Side { BUY, SELL };

enum class OrderStatus { PENDING, FILLED, CANCELLED };

class Order {
public:
  int id;
  Side side;
  double price;
  int quantity;
  int remaining;
  OrderStatus status;
  long long timestamp;

  Order() = default; // ← inside the class
  Order(int id, Side side, double price, int quantity);

  bool isFilled() const;
  void fill(int amount);
  std::string sideToString() const;
  std::string statusToString() const;
  void print() const;
};

#endif