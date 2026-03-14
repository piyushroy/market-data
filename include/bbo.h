#ifndef BBO_H
#define BBO_H

#include <cstdint>
#include <string>
#include <optional>

struct BBO {
    std::string symbol;
    double bestBidPrice;
    uint32_t bestBidSize;
    double bestAskPrice;
    uint32_t bestAskSize;
    uint64_t timestamp;

    BBO() : bestBidPrice(0), bestBidSize(0), bestAskPrice(0), bestAskSize(0), timestamp(0) {}

    BBO(const std::string& sym, double bidPx, uint32_t bidSz, double askPx, uint32_t askSz, uint64_t ts)
        : symbol(sym), bestBidPrice(bidPx), bestBidSize(bidSz),
          bestAskPrice(askPx), bestAskSize(askSz), timestamp(ts) {}

    bool isValid() const { return bestBidPrice > 0 && bestAskPrice > 0; }

    double spread() const { return bestAskPrice - bestBidPrice; }
    double midPrice() const { return (bestBidPrice + bestAskPrice) / 2.0; }
};

#endif