#pragma once
/**
 * @file EventLogger.hpp
 *
 * Append-only event logger for exchange simulator activity.
 *
 * Logging gives the simulator an audit trail: accepted commands, rejected
 * commands, and trades can be written in deterministic text form for debugging,
 * replay comparison, and later benchmark analysis.
 */
#include "domain/Types.hpp"
#include "engine/MatchingEngine.hpp"
#include "protocol/TextParser.hpp"

#include <fstream>
#include <string>

namespace exchange::logging {

class EventLogger {
public:
    explicit EventLogger(const std::string& path);
    ~EventLogger();

    EventLogger(const EventLogger&) = delete;
    EventLogger& operator=(const EventLogger&) = delete;

    bool isOpen() const;
    void logCommand(const protocol::Command& command, engine::CommandStatus status);
    void logTrade(const Trade& trade);
    void logReject(const std::string& source, const std::string& reason);

private:
    static const char* sideToText(Side side);
    static const char* statusToText(engine::CommandStatus status);
    void writeCommandPayload(const protocol::Command& command);

    std::ofstream output;
};

} // namespace exchange::logging

