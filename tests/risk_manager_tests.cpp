#include "risk/RiskManager.hpp"

#include <cassert>

int riskManagerTests() {
    exchange::risk::RiskManager risk(exchange::risk::RiskLimits{
        100,
        150,
        10'000
    });

    const auto accepted = risk.check(exchange::Order{
        1,
        exchange::Side::Buy,
        "AAPL",
        100,
        50
    });
    assert(accepted.status == exchange::risk::RiskStatus::Accepted);

    const auto invalid = risk.check(exchange::Order{
        0,
        exchange::Side::Buy,
        "AAPL",
        100,
        50
    });
    assert(invalid.status == exchange::risk::RiskStatus::InvalidOrder);

    const auto tooLarge = risk.check(exchange::Order{
        2,
        exchange::Side::Buy,
        "AAPL",
        100,
        101
    });
    assert(tooLarge.status == exchange::risk::RiskStatus::MaxOrderQuantityExceeded);

    const auto tooMuchNotional = risk.check(exchange::Order{
        3,
        exchange::Side::Buy,
        "AAPL",
        101,
        100
    });
    assert(tooMuchNotional.status == exchange::risk::RiskStatus::MaxNotionalExceeded);

    risk.onTrade(exchange::Trade{10, 11, "AAPL", 100, 120}, exchange::Side::Buy);
    assert(risk.position("AAPL") == 120);

    const auto positionExceeded = risk.check(exchange::Order{
        4,
        exchange::Side::Buy,
        "AAPL",
        10,
        40
    });
    assert(positionExceeded.status == exchange::risk::RiskStatus::MaxPositionExceeded);

    const auto sellReducesRisk = risk.check(exchange::Order{
        5,
        exchange::Side::Sell,
        "AAPL",
        10,
        40
    });
    assert(sellReducesRisk.status == exchange::risk::RiskStatus::Accepted);

    return 0;
}

