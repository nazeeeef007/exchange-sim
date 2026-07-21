#include "domain/Types.hpp"

#include <cassert>

int protocolTextParserTests();
int orderBookTests();
int matchingEngineTests();
int riskManagerTests();
int positionTrackerTests();
int replayRunnerTests();
int eventLoggerTests();
int sequencerTests();
int blockingQueueTests();
int configTests();
int orderGatewayTests();

int main() {
    exchange::Order order{
        1,
        exchange::Side::Buy,
        "AAPL",
        100,
        50
    };

    assert(order.id == 1);
    assert(order.side == exchange::Side::Buy);
    assert(order.symbol == "AAPL");
    assert(order.price == 100);
    assert(order.quantity == 50);

    protocolTextParserTests();
    orderBookTests();
    matchingEngineTests();
    riskManagerTests();
    positionTrackerTests();
    replayRunnerTests();
    eventLoggerTests();
    sequencerTests();
    blockingQueueTests();
    configTests();
    return orderGatewayTests();
}
