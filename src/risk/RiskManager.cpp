#include "risk/RiskManager.hpp"

#include <cstdlib>
#include <utility>

namespace exchange::risk {

RiskManager::RiskManager(RiskLimits limits)
    : configuredLimits(limits) {
}

RiskResult RiskManager::check(const Order& order) const {
    if (order.id == 0 || order.symbol.empty() || order.price <= 0 || order.quantity <= 0) {
        return RiskResult{RiskStatus::InvalidOrder, "invalid order fields"};
    }

    if (configuredLimits.maxOrderQuantity > 0
        && order.quantity > configuredLimits.maxOrderQuantity) {
        return RiskResult{RiskStatus::MaxOrderQuantityExceeded, "max order quantity exceeded"};
    }

    if (configuredLimits.maxNotional > 0
        && notional(order) > configuredLimits.maxNotional) {
        return RiskResult{RiskStatus::MaxNotionalExceeded, "max notional exceeded"};
    }

    if (configuredLimits.maxAbsolutePosition > 0
        && std::abs(projectedPosition(order)) > configuredLimits.maxAbsolutePosition) {
        return RiskResult{RiskStatus::MaxPositionExceeded, "max position exceeded"};
    }

    return RiskResult{RiskStatus::Accepted, ""};
}

void RiskManager::onTrade(const Trade& trade, Side incomingSide) {
    const int signedQuantity = incomingSide == Side::Buy
        ? trade.quantity
        : -trade.quantity;

    positions[trade.symbol] += signedQuantity;
}

int RiskManager::position(const std::string& symbol) const {
    const auto positionIt = positions.find(symbol);
    if (positionIt == positions.end()) {
        return 0;
    }

    return positionIt->second;
}

const RiskLimits& RiskManager::limits() const {
    return configuredLimits;
}

int RiskManager::projectedPosition(const Order& order) const {
    const int currentPosition = position(order.symbol);
    if (order.side == Side::Buy) {
        return currentPosition + order.quantity;
    }

    return currentPosition - order.quantity;
}

std::int64_t RiskManager::notional(const Order& order) {
    return static_cast<std::int64_t>(order.price) * order.quantity;
}

} // namespace exchange::risk

