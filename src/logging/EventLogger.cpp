#include "logging/EventLogger.hpp"

#include <variant>

namespace exchange::logging {

EventLogger::EventLogger(const std::string& path)
    : output(path, std::ios::app) {
}

EventLogger::~EventLogger() {
    if (output.is_open()) {
        output.flush();
    }
}

bool EventLogger::isOpen() const {
    return output.is_open();
}

void EventLogger::logCommand(const protocol::Command& command, engine::CommandStatus status) {
    if (!output) {
        return;
    }

    output << "COMMAND status=" << statusToText(status) << " ";
    writeCommandPayload(command);
    output << "\n";
}

void EventLogger::logTrade(const Trade& trade) {
    if (!output) {
        return;
    }

    output << "TRADE resting=" << trade.restingOrderId
           << " incoming=" << trade.incomingOrderId
           << " symbol=" << trade.symbol
           << " price=" << trade.price
           << " qty=" << trade.quantity
           << "\n";
}

void EventLogger::logReject(const std::string& source, const std::string& reason) {
    if (!output) {
        return;
    }

    output << "REJECT source=" << source
           << " reason=\"" << reason << "\""
           << "\n";
}

const char* EventLogger::sideToText(Side side) {
    return side == Side::Buy ? "BUY" : "SELL";
}

const char* EventLogger::statusToText(engine::CommandStatus status) {
    return status == engine::CommandStatus::Accepted ? "ACCEPTED" : "REJECTED";
}

void EventLogger::writeCommandPayload(const protocol::Command& command) {
    std::visit(
        [this](const auto& typedCommand) {
            using CommandType = std::decay_t<decltype(typedCommand)>;

            if constexpr (std::is_same_v<CommandType, protocol::AddCommand>) {
                output << "ADD id=" << typedCommand.order.id
                       << " side=" << sideToText(typedCommand.order.side)
                       << " symbol=" << typedCommand.order.symbol
                       << " price=" << typedCommand.order.price
                       << " qty=" << typedCommand.order.quantity;
            } else if constexpr (std::is_same_v<CommandType, protocol::CancelCommand>) {
                output << "CANCEL id=" << typedCommand.orderId;
            } else if constexpr (std::is_same_v<CommandType, protocol::ModifyCommand>) {
                output << "MODIFY id=" << typedCommand.orderId
                       << " qty=" << typedCommand.newQuantity;
            }
        },
        command
    );
}

} // namespace exchange::logging

