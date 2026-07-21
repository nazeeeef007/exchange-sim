#include "positions/PositionTracker.hpp"

#include <cassert>
#include <cmath>

namespace {

bool closeEnough(double lhs, double rhs) {
    return std::fabs(lhs - rhs) < 1e-9;
}

} // namespace

int positionTrackerTests() {
    exchange::positions::PositionTracker tracker;

    tracker.onFill("AAPL", exchange::Side::Buy, 100, 10);
    auto position = tracker.position("AAPL");
    assert(position.quantity == 10);
    assert(closeEnough(position.averagePrice, 100.0));
    assert(closeEnough(position.realizedPnl, 0.0));

    tracker.onFill("AAPL", exchange::Side::Buy, 110, 10);
    position = tracker.position("AAPL");
    assert(position.quantity == 20);
    assert(closeEnough(position.averagePrice, 105.0));

    tracker.onFill("AAPL", exchange::Side::Sell, 120, 5);
    position = tracker.position("AAPL");
    assert(position.quantity == 15);
    assert(closeEnough(position.averagePrice, 105.0));
    assert(closeEnough(position.realizedPnl, 75.0));

    tracker.onFill("AAPL", exchange::Side::Sell, 90, 20);
    position = tracker.position("AAPL");
    assert(position.quantity == -5);
    assert(closeEnough(position.averagePrice, 90.0));
    assert(closeEnough(position.realizedPnl, -150.0));

    tracker.onFill("MSFT", exchange::Side::Sell, 200, 10);
    position = tracker.position("MSFT");
    assert(position.quantity == -10);
    assert(closeEnough(position.averagePrice, 200.0));

    tracker.onFill("MSFT", exchange::Side::Buy, 180, 10);
    position = tracker.position("MSFT");
    assert(position.quantity == 0);
    assert(closeEnough(position.averagePrice, 0.0));
    assert(closeEnough(position.realizedPnl, 200.0));

    tracker.clear();
    assert(tracker.position("AAPL").quantity == 0);

    return 0;
}

