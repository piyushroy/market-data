#include "orderbook.h"
#include <iostream>
#include <iomanip>

void printBBO(const BBO& bbo) {
    std::cout << std::fixed << std::setprecision(2);
    std::cout << "BBO: " << bbo.symbol << "\n";
    std::cout << "  Bid: " << bbo.bestBidPrice << " x " << bbo.bestBidSize << "\n";
    std::cout << "  Ask: " << bbo.bestAskPrice << " x " << bbo.bestAskSize << "\n";
    std::cout << "  Spread: " << bbo.spread() << ", Mid: " << bbo.midPrice() << "\n";
}

void printDepth(const OrderBook& book) {
    std::cout << "\n--- Order Book Depth ---\n";
    std::cout << std::fixed << std::setprecision(2);
    
    std::cout << "Bids:\n";
    auto bids = book.getBidLevels(5);
    for (const auto& [price, qty] : bids) {
        std::cout << "  " << price << " x " << qty << "\n";
    }
    
    std::cout << "Asks:\n";
    auto asks = book.getAskLevels(5);
    for (const auto& [price, qty] : asks) {
        std::cout << "  " << price << " x " << qty << "\n";
    }
}

int main() {
    OrderBook book("AAPL");
    
    std::cout << "=== Market Data Order Book Demo ===\n";
    
    std::cout << "\n--- Adding Orders ---\n";
    uint64_t ord1 = book.addOrder(OrderSide::Bid, OrderType::Limit, 150.00, 100);
    std::cout << "Added BUY order " << ord1 << " @ 150.00 x 100\n";
    
    uint64_t ord2 = book.addOrder(OrderSide::Bid, OrderType::Limit, 149.50, 200);
    std::cout << "Added BUY order " << ord2 << " @ 149.50 x 200\n";
    
    uint64_t ord3 = book.addOrder(OrderSide::Bid, OrderType::Limit, 150.00, 150);
    std::cout << "Added BUY order " << ord3 << " @ 150.00 x 150\n";
    
    uint64_t ord4 = book.addOrder(OrderSide::Ask, OrderType::Limit, 150.50, 100);
    std::cout << "Added SELL order " << ord4 << " @ 150.50 x 100\n";
    
    uint64_t ord5 = book.addOrder(OrderSide::Ask, OrderType::Limit, 151.00, 250);
    std::cout << "Added SELL order " << ord5 << " @ 151.00 x 250\n";
    
    printBBO(book.getBBO());
    printDepth(book);
    
    std::cout << "\n--- Modifying Order ---\n";
    book.modifyOrder(ord2, 300);
    std::cout << "Modified order " << ord2 << " to quantity 300\n";
    printBBO(book.getBBO());
    
    std::cout << "\n--- Cancelling Order ---\n";
    book.cancelOrder(ord4);
    std::cout << "Cancelled order " << ord4 << "\n";
    printBBO(book.getBBO());
    
    std::cout << "\n--- Adding More Orders ---\n";
    book.addOrder(OrderSide::Ask, OrderType::Limit, 150.75, 175);
    book.addOrder(OrderSide::Bid, OrderType::Limit, 149.75, 80);
    printBBO(book.getBBO());
    printDepth(book);
    
    std::cout << "\n=== Demo Complete ===\n";
    
    return 0;
}