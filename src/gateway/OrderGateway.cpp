#include "gateway/OrderGateway.hpp"

#include <variant>

namespace exchange::gateway {

OrderGateway::OrderGateway(
    engine::MatchingEngine& engine,
    risk::RiskManager& riskManager,
    positions::PositionTracker& positionTracker,
    logging::EventLogger* logger
)
    : engine(engine),
      riskManager(riskManager),
      positionTracker(positionTracker),
      logger(logger) {
}

GatewayResult OrderGateway::submit(const protocol::Command& command) {
    return std::visit(
        [this](const auto& typedCommand) {
            return this->submit(typedCommand);
        },
        command
    );
}

GatewayResult OrderGateway::submitAdd(const protocol::AddCommand& command) {
    const risk::RiskResult riskResult = riskManager.check(command.order);
    const protocol::Command wrappedCommand{command};

    if (riskResult.status != risk::RiskStatus::Accepted) {
        recordRejectedCommand(wrappedCommand, riskResult.reason);
        return GatewayResult{GatewayStatus::Rejected, riskResult.reason, {}};
    }

    const engine::CommandResult engineResult = engine.apply(wrappedCommand);
    if (engineResult.status != engine::CommandStatus::Accepted) {
        recordRejectedCommand(wrappedCommand, "engine rejected command");
        return GatewayResult{GatewayStatus::Rejected, "engine rejected command", {}};
    }

    for (const Trade& trade : engineResult.trades) {
        riskManager.onTrade(trade, command.order.side);
        positionTracker.onFill(trade, command.order.side);
    }

    recordAcceptedCommand(wrappedCommand, engineResult.trades);
    return GatewayResult{GatewayStatus::Accepted, "", engineResult.trades};
}

GatewayResult OrderGateway::submitCancel(const protocol::CancelCommand& command) {
    const protocol::Command wrappedCommand{command};
    const engine::CommandResult engineResult = engine.apply(wrappedCommand);

    if (engineResult.status != engine::CommandStatus::Accepted) {
        recordRejectedCommand(wrappedCommand, "engine rejected command");
        return GatewayResult{GatewayStatus::Rejected, "engine rejected command", {}};
    }

    recordAcceptedCommand(wrappedCommand, {});
    return GatewayResult{GatewayStatus::Accepted, "", {}};
}

GatewayResult OrderGateway::submitModify(const protocol::ModifyCommand& command) {
    const protocol::Command wrappedCommand{command};
    const engine::CommandResult engineResult = engine.apply(wrappedCommand);

    if (engineResult.status != engine::CommandStatus::Accepted) {
        recordRejectedCommand(wrappedCommand, "engine rejected command");
        return GatewayResult{GatewayStatus::Rejected, "engine rejected command", {}};
    }

    recordAcceptedCommand(wrappedCommand, {});
    return GatewayResult{GatewayStatus::Accepted, "", {}};
}

void OrderGateway::recordAcceptedCommand(
    const protocol::Command& command,
    const std::vector<Trade>& trades
) {
    if (logger == nullptr) {
        return;
    }

    logger->logCommand(command, engine::CommandStatus::Accepted);
    for (const Trade& trade : trades) {
        logger->logTrade(trade);
    }
}

void OrderGateway::recordRejectedCommand(
    const protocol::Command& command,
    const std::string& reason
) {
    if (logger == nullptr) {
        return;
    }

    logger->logCommand(command, engine::CommandStatus::Rejected);
    logger->logReject("gateway", reason);
}

GatewayResult OrderGateway::submit(const protocol::AddCommand& command) {
    return submitAdd(command);
}

GatewayResult OrderGateway::submit(const protocol::CancelCommand& command) {
    return submitCancel(command);
}

GatewayResult OrderGateway::submit(const protocol::ModifyCommand& command) {
    return submitModify(command);
}

} // namespace exchange::gateway

