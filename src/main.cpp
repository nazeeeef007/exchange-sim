#include "config/Config.hpp"
#include "engine/MatchingEngine.hpp"
#include "gateway/OrderGateway.hpp"
#include "logging/EventLogger.hpp"
#include "positions/PositionTracker.hpp"
#include "replay/ReplayRunner.hpp"
#include "risk/RiskManager.hpp"

#include <iostream>
#include <memory>
#include <optional>
#include <string>

namespace {

struct CliOptions {
    std::string replayPath;
    std::string configPath;
    std::string logPath;
    bool showHelp = false;
};

void printUsage() {
    std::cout
        << "usage: exchange_sim --replay <file> [--config <file>] [--log <file>]\n"
        << "\n"
        << "config keys:\n"
        << "  max_order_quantity=100\n"
        << "  max_position=1000\n"
        << "  max_notional=1000000\n"
        << "  log_path=events.log\n";
}

std::optional<CliOptions> parseArgs(int argc, char* argv[]) {
    CliOptions options;

    for (int i = 1; i < argc; ++i) {
        const std::string arg = argv[i];

        if (arg == "--help" || arg == "-h") {
            options.showHelp = true;
            return options;
        }

        if (arg == "--replay" && i + 1 < argc) {
            options.replayPath = argv[++i];
            continue;
        }

        if (arg == "--config" && i + 1 < argc) {
            options.configPath = argv[++i];
            continue;
        }

        if (arg == "--log" && i + 1 < argc) {
            options.logPath = argv[++i];
            continue;
        }

        return std::nullopt;
    }

    return options;
}

exchange::risk::RiskLimits loadRiskLimits(const std::optional<exchange::config::Config>& config) {
    return exchange::risk::RiskLimits{
        config ? config->getIntOr("max_order_quantity", 1000) : 1000,
        config ? config->getIntOr("max_position", 10000) : 10000,
        config ? config->getIntOr("max_notional", 100000000) : 100000000
    };
}

} // namespace

int main(int argc, char* argv[]) {
    const auto parsedOptions = parseArgs(argc, argv);
    if (!parsedOptions) {
        printUsage();
        return 1;
    }

    const CliOptions options = *parsedOptions;
    if (options.showHelp) {
        printUsage();
        return 0;
    }

    if (options.replayPath.empty()) {
        std::cerr << "missing required --replay <file>\n";
        printUsage();
        return 1;
    }

    std::optional<exchange::config::Config> config;
    if (!options.configPath.empty()) {
        config = exchange::config::Config::loadFromFile(options.configPath);
        if (!config) {
            std::cerr << "could not load config: " << options.configPath << "\n";
            return 1;
        }
    }

    std::string logPath = options.logPath;
    if (logPath.empty() && config) {
        logPath = config->getStringOr("log_path", "");
    }

    std::unique_ptr<exchange::logging::EventLogger> logger;
    if (!logPath.empty()) {
        logger = std::make_unique<exchange::logging::EventLogger>(logPath);
        if (!logger->isOpen()) {
            std::cerr << "could not open log file: " << logPath << "\n";
            return 1;
        }
    }

    exchange::engine::MatchingEngine engine;
    exchange::risk::RiskManager risk(loadRiskLimits(config));
    exchange::positions::PositionTracker positions;
    exchange::gateway::OrderGateway gateway(
        engine,
        risk,
        positions,
        logger.get()
    );

    const exchange::replay::ReplayRunner replay;
    const exchange::replay::ReplaySummary summary = replay.replayFile(options.replayPath, gateway);

    std::cout << "replay lines=" << summary.linesRead
              << " applied=" << summary.commandsApplied
              << " rejected=" << summary.commandsRejected
              << " trades=" << summary.tradesProduced
              << "\n";

    for (const exchange::replay::ReplayRejectedLine& rejected : summary.rejectedLines) {
        std::cout << "reject line=" << rejected.lineNumber
                  << " reason=\"" << rejected.reason << "\""
                  << " text=\"" << rejected.line << "\""
                  << "\n";
    }

    return summary.rejectedLines.empty() ? 0 : 2;
}
