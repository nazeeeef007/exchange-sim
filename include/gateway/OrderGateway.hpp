#pragma once
/**
 * @file OrderGateway.hpp
 *
 * Orchestration layer for command submission.
 *
 * The gateway is where the project becomes end-to-end: commands pass through
 * risk checks, matching, position updates, and optional logging in one place.
 */
#include "engine/MatchingEngine.hpp"
#include "logging/EventLogger.hpp"
#include "positions/PositionTracker.hpp"
#include "risk/RiskManager.hpp"

#include <string>
#include <vector>

namespace exchange::gateway {

enum class GatewayStatus {
    Accepted,
    Rejected
};

struct GatewayResult {
    GatewayStatus status = GatewayStatus::Rejected;
    std::string reason;
    std::vector<Trade> trades;
};

class OrderGateway {
public:
    OrderGateway(
        engine::MatchingEngine& engine,
        risk::RiskManager& riskManager,
        positions::PositionTracker& positionTracker,
        logging::EventLogger* logger = nullptr
    );

    GatewayResult submit(const protocol::Command& command);

private:
    GatewayResult submit(const protocol::AddCommand& command);
    GatewayResult submit(const protocol::CancelCommand& command);
    GatewayResult submit(const protocol::ModifyCommand& command);
    GatewayResult submitAdd(const protocol::AddCommand& command);
    GatewayResult submitCancel(const protocol::CancelCommand& command);
    GatewayResult submitModify(const protocol::ModifyCommand& command);
    void recordAcceptedCommand(const protocol::Command& command, const std::vector<Trade>& trades);
    void recordRejectedCommand(const protocol::Command& command, const std::string& reason);

    engine::MatchingEngine& engine;
    risk::RiskManager& riskManager;
    positions::PositionTracker& positionTracker;
    logging::EventLogger* logger = nullptr;
};

} // namespace exchange::gateway
