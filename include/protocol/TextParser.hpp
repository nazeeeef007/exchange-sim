#pragma once
/**
 * @file TextParser.hpp
 *
 * Text command parser for the exchange simulator.
 *
 * Supported commands:
 * - ADD <id> <BUY|SELL> <symbol> <price> <quantity>
 * - CANCEL <id>
 * - MODIFY <id> <newQuantity>
 *
 * What this file teaches:
 * - How to convert external text input into typed C++ commands.
 * - How std::variant represents one of several command types.
 * - How std::optional represents parse success or failure.
 * - Why parsing should validate all fields before creating domain objects.
 */
#include "domain/Types.hpp"

#include <cstdint>
#include <optional>
#include <string>
#include <variant>

namespace exchange::protocol {

struct AddCommand {
    Order order;
};

struct CancelCommand {
    std::uint64_t orderId = 0;
};

struct ModifyCommand {
    std::uint64_t orderId = 0;
    int newQuantity = 0;
};

using Command = std::variant<AddCommand, CancelCommand, ModifyCommand>;

class TextParser {
public:
    std::optional<Command> parseLine(const std::string& line) const;

private:
    static std::optional<Side> parseSide(const std::string& token);
};

} // namespace exchange::protocol

