#include "orderbook.h"
#include <algorithm>
#include <chrono>

OrderBook::OrderBook(const std::string& sym) 
    : symbol(sym), nextOrderId(1), lastUpdateTime(0) {}

uint64_t OrderBook::addOrder(OrderSide side, OrderType type, double price, uint32_t quantity) {
    uint64_t orderId = nextOrderId++;
    auto order = std::make_shared<Order>(orderId, symbol, side, type, price, quantity,
                                         std::chrono::steady_clock::now().time_since_epoch().count());
    
    orders[orderId] = order;
    
    auto& levels = (side == OrderSide::Bid) ? bidLevels : askLevels;
    updatePriceLevel(levels, order, true);
    lastUpdateTime = order->timestamp;
    
    return orderId;
}

bool OrderBook::cancelOrder(uint64_t orderId) {
    auto it = orders.find(orderId);
    if (it == orders.end()) return false;
    
    const auto& order = it->second;
    auto& levels = (order->side == OrderSide::Bid) ? bidLevels : askLevels;
    updatePriceLevel(levels, order, false);
    
    orders.erase(it);
    lastUpdateTime = std::chrono::steady_clock::now().time_since_epoch().count();
    
    return true;
}

bool OrderBook::modifyOrder(uint64_t orderId, uint32_t newQuantity) {
    auto it = orders.find(orderId);
    if (it == orders.end()) return false;
    
    auto& order = it->second;
    int32_t qtyDiff = static_cast<int32_t>(newQuantity) - static_cast<int32_t>(order->remainingQty);
    
    if (qtyDiff < 0) {
        auto& levels = (order->side == OrderSide::Bid) ? bidLevels : askLevels;
        updatePriceLevel(levels, order, false);
        order->remainingQty = newQuantity;
        updatePriceLevel(levels, order, true);
    } else {
        order->remainingQty = newQuantity;
    }
    
    order->quantity = newQuantity;
    lastUpdateTime = std::chrono::steady_clock::now().time_since_epoch().count();
    
    return true;
}

const OrderPtr& OrderBook::getOrder(uint64_t orderId) const {
    static OrderPtr nullPtr;
    auto it = orders.find(orderId);
    return (it != orders.end()) ? it->second : nullPtr;
}

void OrderBook::updatePriceLevel(std::map<double, PriceLevelPtr>& levels, 
                                  const OrderPtr& order, bool add) {
    double price = order->price;
    uint32_t qty = order->remainingQty;
    
    if (add) {
        auto& level = levels[price];
        if (!level) {
            level = std::make_shared<PriceLevel>();
            level->price = price;
        }
        level->orders[order->orderId] = order;
        level->totalQty += qty;
    } else {
        auto it = levels.find(price);
        if (it != levels.end()) {
            auto& level = it->second;
            level->totalQty -= qty;
            level->orders.erase(order->orderId);
            if (level->orders.empty()) {
                levels.erase(it);
            }
        }
    }
}

BBO OrderBook::getBBO() const {
    BBO bbo(symbol, 0, 0, 0, 0, lastUpdateTime);
    
    if (!bidLevels.empty()) {
        auto bestBid = bidLevels.rbegin();
        bbo.bestBidPrice = bestBid->first;
        bbo.bestBidSize = bestBid->second->totalQty;
    }
    
    if (!askLevels.empty()) {
        auto bestAsk = askLevels.begin();
        bbo.bestAskPrice = bestAsk->first;
        bbo.bestAskSize = bestAsk->second->totalQty;
    }
    
    return bbo;
}

std::vector<std::pair<double, uint32_t>> OrderBook::getBidLevels(int depth) const {
    std::vector<std::pair<double, uint32_t>> result;
    auto it = bidLevels.rbegin();
    for (int i = 0; i < depth && it != bidLevels.rend(); ++i, ++it) {
        result.push_back({it->first, it->second->totalQty});
    }
    return result;
}

std::vector<std::pair<double, uint32_t>> OrderBook::getAskLevels(int depth) const {
    std::vector<std::pair<double, uint32_t>> result;
    auto it = askLevels.begin();
    for (int i = 0; i < depth && it != askLevels.end(); ++i, ++it) {
        result.push_back({it->first, it->second->totalQty});
    }
    return result;
}