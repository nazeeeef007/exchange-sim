#pragma once
/**
 * @file ReplayRunner.hpp
 *
 * Deterministic replay of text command logs.
 *
 * Replay reads one command per line, parses it, applies it to the matching
 * engine, and records summary counts. This is the foundation for reproducing
 * bugs and benchmarking the same input repeatedly.
 */
#include "engine/MatchingEngine.hpp"
#include "gateway/OrderGateway.hpp"
#include "protocol/TextParser.hpp"

#include <cstddef>
#include <fstream>
#include <functional>
#include <string>
#include <vector>

namespace exchange::replay {

struct ReplayRejectedLine {
    std::size_t lineNumber = 0;
    std::string line;
    std::string reason;
};

struct ReplaySummary {
    std::size_t linesRead = 0;
    std::size_t commandsApplied = 0;
    std::size_t commandsRejected = 0;
    std::size_t tradesProduced = 0;
    std::vector<ReplayRejectedLine> rejectedLines;
};

class ReplayRunner {
public:
    ReplaySummary replayFile(
        const std::string& path,
        engine::MatchingEngine& engine
    ) const;

    ReplaySummary replayFile(
        const std::string& path,
        gateway::OrderGateway& gateway
    ) const;

private:
    ReplaySummary replayLines(
        std::ifstream& input,
        const std::string& path,
        const std::function<bool(const protocol::Command&, std::size_t, const std::string&, ReplaySummary&)>& applyCommand
    ) const;

    protocol::TextParser parser;
};

} // namespace exchange::replay
