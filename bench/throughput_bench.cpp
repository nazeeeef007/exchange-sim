#include "engine/MatchingEngine.hpp"
#include "gateway/OrderGateway.hpp"
#include "positions/PositionTracker.hpp"
#include "protocol/TextParser.hpp"
#include "risk/RiskManager.hpp"

#include <chrono>
#include <cstdint>
#include <iostream>
#include <string>
#include <vector>

int main() {
    constexpr int iterations = 200'000;

    std::vector<std::string> commands;
    commands.reserve(iterations);

    for (int i = 0; i < iterations; ++i) {
        const std::uint64_t id = static_cast<std::uint64_t>(i + 1);
        const int price = 100 + (i % 10);
        const int quantity = 1 + (i % 25);

        if (i % 3 == 0) {
            commands.push_back(
                "ADD " + std::to_string(id) + " BUY AAPL "
                + std::to_string(price) + " "
                + std::to_string(quantity)
            );
        } else {
            commands.push_back(
                "ADD " + std::to_string(id) + " SELL AAPL "
                + std::to_string(price) + " "
                + std::to_string(quantity)
            );
        }
    }

    exchange::protocol::TextParser parser;
    exchange::engine::MatchingEngine engine;
    exchange::risk::RiskManager risk(exchange::risk::RiskLimits{
        1'000'000,
        1'000'000,
        1'000'000'000
    });
    exchange::positions::PositionTracker positions;
    exchange::gateway::OrderGateway gateway(engine, risk, positions);

    const auto start = std::chrono::steady_clock::now();

    std::size_t parsed = 0;
    std::size_t accepted = 0;
    std::size_t trades = 0;

    for (const std::string& commandText : commands) {
        const auto command = parser.parseLine(commandText);
        if (!command) {
            continue;
        }

        ++parsed;
        const exchange::gateway::GatewayResult result = gateway.submit(*command);
        if (result.status == exchange::gateway::GatewayStatus::Accepted) {
            ++accepted;
            trades += result.trades.size();
        }
    }

    const auto end = std::chrono::steady_clock::now();
    const auto elapsedUs = std::chrono::duration_cast<std::chrono::microseconds>(end - start).count();
    const double seconds = static_cast<double>(elapsedUs) / 1'000'000.0;
    const double commandsPerSecond = seconds > 0.0
        ? static_cast<double>(parsed) / seconds
        : 0.0;

    std::cout << "commands=" << commands.size()
              << " parsed=" << parsed
              << " accepted=" << accepted
              << " trades=" << trades
              << " elapsed_us=" << elapsedUs
              << " commands_per_sec=" << static_cast<std::uint64_t>(commandsPerSecond)
              << "\n";
}
