#ifndef ORDERBOOK_H
#define ORDERBOOK_H

#include "order.h"
#include "bbo.h"
#include <map>
#include <set>
#include <unordered_map>
#include <memory>
#include <string>
#include <vector>

struct PriceLevel {
    double price;
    uint32_t totalQty;
    std::map<uint64_t, OrderPtr> orders;

    bool operator<(const PriceLevel& other) const { return price < other.price; }
};

using PriceLevelPtr = std::shared_ptr<PriceLevel>;

class OrderBook {
private:
    std::string symbol;
    std::map<double, PriceLevelPtr> bidLevels;
    std::map<double, PriceLevelPtr> askLevels;
    std::unordered_map<uint64_t, OrderPtr> orders;
    uint64_t nextOrderId;
    uint64_t lastUpdateTime;

    void updatePriceLevel(std::map<double, PriceLevelPtr>& levels, const OrderPtr& order, bool add);
    void updateBBO();

public:
    OrderBook(const std::string& sym);
    ~OrderBook() = default;

    uint64_t addOrder(OrderSide side, OrderType type, double price, uint32_t quantity);
    bool cancelOrder(uint64_t orderId);
    bool modifyOrder(uint64_t orderId, uint32_t newQuantity);
    const OrderPtr& getOrder(uint64_t orderId) const;

    BBO getBBO() const;
    std::vector<std::pair<double, uint32_t>> getBidLevels(int depth = 5) const;
    std::vector<std::pair<double, uint32_t>> getAskLevels(int depth = 5) const;

    uint64_t getLastUpdateTime() const { return lastUpdateTime; }
};

#endif