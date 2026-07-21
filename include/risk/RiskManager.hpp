#pragma once
/**
 * @file RiskManager.hpp
 *
 * Pre-trade risk checks for incoming orders.
 *
 * The risk manager rejects orders that would exceed configured limits before
 * they reach the matching engine. This keeps validation separate from matching
 * logic and makes each rule easy to test.
 */
#include "domain/Types.hpp"

#include <cstdint>
#include <string>
#include <unordered_map>

namespace exchange::risk {

struct RiskLimits {
    int maxOrderQuantity = 0;
    int maxAbsolutePosition = 0;
    std::int64_t maxNotional = 0;
};

enum class RiskStatus {
    Accepted,
    InvalidOrder,
    MaxOrderQuantityExceeded,
    MaxPositionExceeded,
    MaxNotionalExceeded
};

struct RiskResult {
    RiskStatus status = RiskStatus::InvalidOrder;
    std::string reason;
};

class RiskManager {
public:
    explicit RiskManager(RiskLimits limits);

    RiskResult check(const Order& order) const;
    void onTrade(const Trade& trade, Side incomingSide);
    int position(const std::string& symbol) const;
    const RiskLimits& limits() const;

private:
    int projectedPosition(const Order& order) const;
    static std::int64_t notional(const Order& order);

    RiskLimits configuredLimits;
    std::unordered_map<std::string, int> positions;
};

} // namespace exchange::risk

