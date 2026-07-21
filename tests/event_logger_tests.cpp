#include "logging/EventLogger.hpp"

#include <cassert>
#include <cstdio>
#include <fstream>
#include <sstream>
#include <string>

int eventLoggerTests() {
    const std::string path = "event_logger_test.log";
    std::remove(path.c_str());

    {
        exchange::logging::EventLogger logger(path);
        assert(logger.isOpen());

        logger.logCommand(
            exchange::protocol::Command{exchange::protocol::AddCommand{
                exchange::Order{1, exchange::Side::Buy, "AAPL", 100, 50}
            }},
            exchange::engine::CommandStatus::Accepted
        );

        logger.logTrade(exchange::Trade{1, 2, "AAPL", 100, 25});
        logger.logReject("parser", "parse failed");
    }

    std::ifstream input(path);
    std::stringstream buffer;
    buffer << input.rdbuf();
    const std::string contents = buffer.str();

    assert(contents.find("COMMAND status=ACCEPTED ADD id=1 side=BUY symbol=AAPL price=100 qty=50") != std::string::npos);
    assert(contents.find("TRADE resting=1 incoming=2 symbol=AAPL price=100 qty=25") != std::string::npos);
    assert(contents.find("REJECT source=parser reason=\"parse failed\"") != std::string::npos);

    std::remove(path.c_str());
    return 0;
}

