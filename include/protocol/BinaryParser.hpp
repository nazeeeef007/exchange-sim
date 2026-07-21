#pragma once
/**
 * @file BinaryParser.hpp
 *
 * Binary command parser for the exchange simulator.
 *
 * Text commands are good for learning and debugging. Binary protocols are closer
 * to real trading feeds: fixed-width fields, explicit byte order, and strict
 * bounds checks. This parser converts raw bytes into the same Command variant
 * used by the text parser.
 *
 * Format:
 * - ADD:
 *   [type:1][id:u64][side:1][symbolLen:1][symbol bytes][price:i32][quantity:i32]
 * - CANCEL:
 *   [type:1][id:u64]
 * - MODIFY:
 *   [type:1][id:u64][newQuantity:i32]
 *
 * Multi-byte integers are big-endian.
 */
#include "protocol/TextParser.hpp"

#include <cstddef>
#include <cstdint>
#include <optional>

namespace exchange::protocol {

class BinaryParser {
public:
    std::optional<Command> parse(const std::uint8_t* data, std::size_t size) const;

private:
    enum class WireCommandType : std::uint8_t {
        Add = 1,
        Cancel = 2,
        Modify = 3
    };

    enum class WireSide : std::uint8_t {
        Buy = 1,
        Sell = 2
    };

    static std::uint64_t readU64(const std::uint8_t* data);
    static std::int32_t readI32(const std::uint8_t* data);
    static std::optional<Side> parseSide(std::uint8_t value);
};

} // namespace exchange::protocol

