#include "positions/PositionTracker.hpp"

#include <cmath>

namespace exchange::positions {

void PositionTracker::onFill(const std::string& symbol, Side side, int price, int quantity) {
    if (symbol.empty() || price <= 0 || quantity <= 0) {
        return;
    }

    Position& current = positions[symbol];
    const int fillQuantity = signedQuantity(side, quantity);

    if (current.quantity == 0 || sameDirection(current.quantity, fillQuantity)) {
        const int newQuantity = current.quantity + fillQuantity;
        const double oldNotional = std::abs(current.quantity) * current.averagePrice;
        const double fillNotional = quantity * static_cast<double>(price);

        current.quantity = newQuantity;
        current.averagePrice = (oldNotional + fillNotional) / std::abs(newQuantity);
        return;
    }

    const int closingQuantity = std::min(std::abs(current.quantity), quantity);
    if (current.quantity > 0) {
        current.realizedPnl += closingQuantity * (price - current.averagePrice);
    } else {
        current.realizedPnl += closingQuantity * (current.averagePrice - price);
    }

    const int newQuantity = current.quantity + fillQuantity;
    if (newQuantity == 0) {
        current.quantity = 0;
        current.averagePrice = 0.0;
        return;
    }

    if (sameDirection(current.quantity, newQuantity)) {
        current.quantity = newQuantity;
        return;
    }

    current.quantity = newQuantity;
    current.averagePrice = static_cast<double>(price);
}

void PositionTracker::onFill(const Trade& trade, Side side) {
    onFill(trade.symbol, side, trade.price, trade.quantity);
}

Position PositionTracker::position(const std::string& symbol) const {
    const auto positionIt = positions.find(symbol);
    if (positionIt == positions.end()) {
        return Position{};
    }

    return positionIt->second;
}

double PositionTracker::realizedPnl(const std::string& symbol) const {
    return position(symbol).realizedPnl;
}

void PositionTracker::clear() {
    positions.clear();
}

int PositionTracker::signedQuantity(Side side, int quantity) {
    return side == Side::Buy ? quantity : -quantity;
}

bool PositionTracker::sameDirection(int lhs, int rhs) {
    return (lhs > 0 && rhs > 0) || (lhs < 0 && rhs < 0);
}

} // namespace exchange::positions

