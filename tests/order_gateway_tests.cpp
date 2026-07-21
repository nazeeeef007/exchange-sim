#include "gateway/OrderGateway.hpp"

#include <cassert>

int orderGatewayTests() {
    exchange::engine::MatchingEngine engine;
    exchange::risk::RiskManager risk(exchange::risk::RiskLimits{
        100,
        100,
        10'000
    });
    exchange::positions::PositionTracker positions;
    exchange::gateway::OrderGateway gateway(engine, risk, positions);

    const auto buy = gateway.submit(exchange::protocol::Command{exchange::protocol::AddCommand{
        exchange::Order{1, exchange::Side::Buy, "AAPL", 100, 10}
    }});
    assert(buy.status == exchange::gateway::GatewayStatus::Accepted);
    assert(buy.trades.empty());
    assert(engine.bestBid("AAPL") == 100);

    const auto risky = gateway.submit(exchange::protocol::Command{exchange::protocol::AddCommand{
        exchange::Order{2, exchange::Side::Buy, "AAPL", 100, 101}
    }});
    assert(risky.status == exchange::gateway::GatewayStatus::Rejected);

    const auto crossingSell = gateway.submit(exchange::protocol::Command{exchange::protocol::AddCommand{
        exchange::Order{3, exchange::Side::Sell, "AAPL", 99, 4}
    }});
    assert(crossingSell.status == exchange::gateway::GatewayStatus::Accepted);
    assert(crossingSell.trades.size() == 1);
    assert(crossingSell.trades[0].quantity == 4);
    assert(positions.position("AAPL").quantity == -4);
    assert(risk.position("AAPL") == -4);

    const auto modify = gateway.submit(exchange::protocol::Command{exchange::protocol::ModifyCommand{1, 3}});
    assert(modify.status == exchange::gateway::GatewayStatus::Accepted);

    const auto cancel = gateway.submit(exchange::protocol::Command{exchange::protocol::CancelCommand{1}});
    assert(cancel.status == exchange::gateway::GatewayStatus::Accepted);
    assert(!engine.contains(1));

    const auto missingCancel = gateway.submit(exchange::protocol::Command{exchange::protocol::CancelCommand{99}});
    assert(missingCancel.status == exchange::gateway::GatewayStatus::Rejected);

    return 0;
}

