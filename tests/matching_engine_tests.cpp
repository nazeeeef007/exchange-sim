#include "engine/MatchingEngine.hpp"

#include <cassert>

int matchingEngineTests() {
    exchange::engine::MatchingEngine engine;

    const auto addBuy = engine.apply(exchange::protocol::Command{exchange::protocol::AddCommand{
        exchange::Order{1, exchange::Side::Buy, "AAPL", 100, 10}
    }});
    assert(addBuy.status == exchange::engine::CommandStatus::Accepted);
    assert(addBuy.trades.empty());
    assert(engine.bestBid("AAPL") == 100);
    assert(engine.bookCount() == 1);

    const auto addOtherSymbol = engine.apply(exchange::protocol::Command{exchange::protocol::AddCommand{
        exchange::Order{2, exchange::Side::Sell, "MSFT", 250, 5}
    }});
    assert(addOtherSymbol.status == exchange::engine::CommandStatus::Accepted);
    assert(engine.bestAsk("MSFT") == 250);
    assert(engine.bookCount() == 2);

    const auto modify = engine.apply(exchange::protocol::Command{exchange::protocol::ModifyCommand{1, 15}});
    assert(modify.status == exchange::engine::CommandStatus::Accepted);

    const auto crossingSell = engine.apply(exchange::protocol::Command{exchange::protocol::AddCommand{
        exchange::Order{3, exchange::Side::Sell, "AAPL", 99, 7}
    }});
    assert(crossingSell.status == exchange::engine::CommandStatus::Accepted);
    assert(crossingSell.trades.size() == 1);
    assert(crossingSell.trades[0].restingOrderId == 1);
    assert(crossingSell.trades[0].incomingOrderId == 3);
    assert(crossingSell.trades[0].symbol == "AAPL");
    assert(crossingSell.trades[0].price == 100);
    assert(crossingSell.trades[0].quantity == 7);
    assert(engine.bestBid("AAPL") == 100);

    const auto cancel = engine.apply(exchange::protocol::Command{exchange::protocol::CancelCommand{1}});
    assert(cancel.status == exchange::engine::CommandStatus::Accepted);
    assert(!engine.contains(1));
    assert(!engine.bestBid("AAPL"));

    const auto missingCancel = engine.apply(exchange::protocol::Command{exchange::protocol::CancelCommand{99}});
    assert(missingCancel.status == exchange::engine::CommandStatus::Rejected);

    return 0;
}
