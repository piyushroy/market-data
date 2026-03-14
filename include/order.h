#ifndef ORDER_H
#define ORDER_H

#include <cstdint>
#include <string>
#include <memory>

enum class OrderSide { Bid, Ask };
enum class OrderType { Limit, Market };
enum class OrderStatus { New, PartiallyFilled, Filled, Cancelled, Rejected };

struct Order {
    uint64_t orderId;
    std::string symbol;
    OrderSide side;
    OrderType type;
    double price;
    uint32_t quantity;
    uint32_t remainingQty;
    uint64_t timestamp;
    OrderStatus status;

    Order(uint64_t id, const std::string& sym, OrderSide s, OrderType t,
          double p, uint32_t q, uint64_t ts)
        : orderId(id), symbol(sym), side(s), type(t), price(p),
          quantity(q), remainingQty(q), timestamp(ts), status(OrderStatus::New) {}
};

using OrderPtr = std::shared_ptr<Order>;

#endif