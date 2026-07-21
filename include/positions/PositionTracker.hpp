#pragma once
/**
 * @file PositionTracker.hpp
 *
 * Tracks net position, average open price, and realized PnL by symbol.
 *
 * The tracker consumes fills from the perspective of our own orders. A buy fill
 * increases position, while a sell fill decreases position. Reducing or closing
 * an existing position realizes PnL.
 */
#include "domain/Types.hpp"

#include <string>
#include <unordered_map>

namespace exchange::positions {

struct Position {
    int quantity = 0;
    double averagePrice = 0.0;
    double realizedPnl = 0.0;
};

class PositionTracker {
public:
    void onFill(const std::string& symbol, Side side, int price, int quantity);
    void onFill(const Trade& trade, Side side);

    Position position(const std::string& symbol) const;
    double realizedPnl(const std::string& symbol) const;
    void clear();

private:
    static int signedQuantity(Side side, int quantity);
    static bool sameDirection(int lhs, int rhs);

    std::unordered_map<std::string, Position> positions;
};

} // namespace exchange::positions

