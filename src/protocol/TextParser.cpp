#include "protocol/TextParser.hpp"

#include <sstream>

namespace exchange::protocol {

std::optional<Command> TextParser::parseLine(const std::string& line) const {
    std::istringstream input(line);

    std::string command;
    input >> command;

    if (command == "ADD") {
        std::uint64_t id = 0;
        std::string sideToken;
        std::string symbol;
        int price = 0;
        int quantity = 0;

        if (!(input >> id >> sideToken >> symbol >> price >> quantity)) {
            return std::nullopt;
        }

        std::string extra;
        if (input >> extra) {
            return std::nullopt;
        }

        const std::optional<Side> side = parseSide(sideToken);
        if (!side || id == 0 || symbol.empty() || price <= 0 || quantity <= 0) {
            return std::nullopt;
        }

        return AddCommand{
            Order{
                id,
                *side,
                symbol,
                price,
                quantity
            }
        };
    }

    if (command == "CANCEL") {
        std::uint64_t orderId = 0;

        if (!(input >> orderId)) {
            return std::nullopt;
        }

        std::string extra;
        if (input >> extra || orderId == 0) {
            return std::nullopt;
        }

        return CancelCommand{orderId};
    }

    if (command == "MODIFY") {
        std::uint64_t orderId = 0;
        int newQuantity = 0;

        if (!(input >> orderId >> newQuantity)) {
            return std::nullopt;
        }

        std::string extra;
        if (input >> extra || orderId == 0 || newQuantity <= 0) {
            return std::nullopt;
        }

        return ModifyCommand{orderId, newQuantity};
    }

    return std::nullopt;
}

std::optional<Side> TextParser::parseSide(const std::string& token) {
    if (token == "BUY") {
        return Side::Buy;
    }

    if (token == "SELL") {
        return Side::Sell;
    }

    return std::nullopt;
}

} // namespace exchange::protocol

