#include "gateway/OrderGateway.hpp"
#include "positions/PositionTracker.hpp"
#include "replay/ReplayRunner.hpp"
#include "risk/RiskManager.hpp"

#include <cassert>
#include <cstdio>
#include <fstream>
#include <string>

int replayRunnerTests() {
    const std::string path = "replay_runner_test_commands.txt";

    {
        std::ofstream output(path);
        output << "ADD 1 BUY AAPL 100 10\n";
        output << "ADD 2 SELL AAPL 99 4\n";
        output << "BAD LINE\n";
        output << "CANCEL 1\n";
    }

    exchange::engine::MatchingEngine engine;
    const exchange::replay::ReplayRunner runner;
    const exchange::replay::ReplaySummary summary = runner.replayFile(path, engine);

    assert(summary.linesRead == 4);
    assert(summary.commandsApplied == 3);
    assert(summary.commandsRejected == 1);
    assert(summary.tradesProduced == 1);
    assert(summary.rejectedLines.size() == 1);
    assert(summary.rejectedLines[0].lineNumber == 3);
    assert(!engine.bestBid("AAPL"));

    std::remove(path.c_str());

    const exchange::replay::ReplaySummary missing = runner.replayFile("missing_replay_file.txt", engine);
    assert(missing.linesRead == 0);
    assert(missing.rejectedLines.size() == 1);

    const std::string gatewayPath = "replay_runner_gateway_commands.txt";

    {
        std::ofstream output(gatewayPath);
        output << "ADD 10 BUY MSFT 200 10\n";
        output << "ADD 11 SELL MSFT 199 4\n";
        output << "ADD 12 BUY MSFT 200 1000\n";
    }

    exchange::engine::MatchingEngine gatewayEngine;
    exchange::risk::RiskManager risk(exchange::risk::RiskLimits{
        100,
        100,
        100'000
    });
    exchange::positions::PositionTracker positions;
    exchange::gateway::OrderGateway gateway(gatewayEngine, risk, positions);

    const exchange::replay::ReplaySummary gatewaySummary = runner.replayFile(gatewayPath, gateway);
    assert(gatewaySummary.linesRead == 3);
    assert(gatewaySummary.commandsApplied == 2);
    assert(gatewaySummary.commandsRejected == 1);
    assert(gatewaySummary.tradesProduced == 1);
    assert(positions.position("MSFT").quantity == -4);
    assert(risk.position("MSFT") == -4);

    std::remove(gatewayPath.c_str());

    return 0;
}
