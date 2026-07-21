#include "replay/ReplayRunner.hpp"

namespace exchange::replay {

ReplaySummary ReplayRunner::replayFile(
    const std::string& path,
    engine::MatchingEngine& engine
) const {
    std::ifstream input(path);

    if (!input) {
        ReplaySummary summary;
        summary.rejectedLines.push_back(ReplayRejectedLine{
            0,
            path,
            "could not open replay file"
        });
        return summary;
    }

    return replayLines(
        input,
        path,
        [&engine](
            const protocol::Command& command,
            std::size_t lineNumber,
            const std::string& line,
            ReplaySummary& summary
        ) {
            const engine::CommandResult result = engine.apply(command);
            if (result.status == engine::CommandStatus::Rejected) {
                ++summary.commandsRejected;
                summary.rejectedLines.push_back(ReplayRejectedLine{
                    lineNumber,
                    line,
                    "engine rejected command"
                });
                return false;
            }

            ++summary.commandsApplied;
            summary.tradesProduced += result.trades.size();
            return true;
        }
    );
}

ReplaySummary ReplayRunner::replayFile(
    const std::string& path,
    gateway::OrderGateway& gateway
) const {
    std::ifstream input(path);

    if (!input) {
        ReplaySummary summary;
        summary.rejectedLines.push_back(ReplayRejectedLine{
            0,
            path,
            "could not open replay file"
        });
        return summary;
    }

    return replayLines(
        input,
        path,
        [&gateway](
            const protocol::Command& command,
            std::size_t lineNumber,
            const std::string& line,
            ReplaySummary& summary
        ) {
            const gateway::GatewayResult result = gateway.submit(command);
            if (result.status == gateway::GatewayStatus::Rejected) {
                ++summary.commandsRejected;
                summary.rejectedLines.push_back(ReplayRejectedLine{
                    lineNumber,
                    line,
                    result.reason
                });
                return false;
            }

            ++summary.commandsApplied;
            summary.tradesProduced += result.trades.size();
            return true;
        }
    );
}

ReplaySummary ReplayRunner::replayLines(
    std::ifstream& input,
    const std::string& path,
    const std::function<bool(const protocol::Command&, std::size_t, const std::string&, ReplaySummary&)>& applyCommand
) const {
    (void)path;
    ReplaySummary summary;
    std::string line;

    while (std::getline(input, line)) {
        ++summary.linesRead;

        if (line.empty()) {
            continue;
        }

        const auto command = parser.parseLine(line);
        if (!command) {
            ++summary.commandsRejected;
            summary.rejectedLines.push_back(ReplayRejectedLine{
                summary.linesRead,
                line,
                "parse failed"
            });
            continue;
        }

        applyCommand(*command, summary.linesRead, line, summary);
    }

    return summary;
}

} // namespace exchange::replay
