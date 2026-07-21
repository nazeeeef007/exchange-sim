#include "protocol/BinaryParser.hpp"

#include <string>

namespace exchange::protocol {

std::optional<Command> BinaryParser::parse(const std::uint8_t* data, std::size_t size) const {
    if (data == nullptr || size == 0) {
        return std::nullopt;
    }

    const auto type = static_cast<WireCommandType>(data[0]);

    if (type == WireCommandType::Cancel) {
        constexpr std::size_t cancelSize = 1 + 8;
        if (size != cancelSize) {
            return std::nullopt;
        }

        const std::uint64_t id = readU64(data + 1);
        if (id == 0) {
            return std::nullopt;
        }

        return CancelCommand{id};
    }

    if (type == WireCommandType::Modify) {
        constexpr std::size_t modifySize = 1 + 8 + 4;
        if (size != modifySize) {
            return std::nullopt;
        }

        const std::uint64_t id = readU64(data + 1);
        const int quantity = readI32(data + 9);

        if (id == 0 || quantity <= 0) {
            return std::nullopt;
        }

        return ModifyCommand{id, quantity};
    }

    if (type != WireCommandType::Add) {
        return std::nullopt;
    }

    constexpr std::size_t fixedAddPrefixSize = 1 + 8 + 1 + 1;
    constexpr std::size_t fixedAddSuffixSize = 4 + 4;

    if (size < fixedAddPrefixSize + fixedAddSuffixSize) {
        return std::nullopt;
    }

    const std::uint64_t id = readU64(data + 1);
    const std::optional<Side> side = parseSide(data[9]);
    const std::uint8_t symbolLength = data[10];
    const std::size_t expectedSize = fixedAddPrefixSize + symbolLength + fixedAddSuffixSize;

    if (size != expectedSize || id == 0 || !side || symbolLength == 0) {
        return std::nullopt;
    }

    const char* symbolStart = reinterpret_cast<const char*>(data + fixedAddPrefixSize);
    const std::uint8_t* priceStart = data + fixedAddPrefixSize + symbolLength;
    const std::uint8_t* quantityStart = priceStart + 4;

    const int price = readI32(priceStart);
    const int quantity = readI32(quantityStart);

    if (price <= 0 || quantity <= 0) {
        return std::nullopt;
    }

    return AddCommand{
        Order{
            id,
            *side,
            std::string(symbolStart, symbolLength),
            price,
            quantity
        }
    };
}

std::uint64_t BinaryParser::readU64(const std::uint8_t* data) {
    std::uint64_t value = 0;
    for (std::size_t i = 0; i < 8; ++i) {
        value = (value << 8) | data[i];
    }

    return value;
}

std::int32_t BinaryParser::readI32(const std::uint8_t* data) {
    const std::uint32_t value =
        (static_cast<std::uint32_t>(data[0]) << 24)
        | (static_cast<std::uint32_t>(data[1]) << 16)
        | (static_cast<std::uint32_t>(data[2]) << 8)
        | static_cast<std::uint32_t>(data[3]);

    return static_cast<std::int32_t>(value);
}

std::optional<Side> BinaryParser::parseSide(std::uint8_t value) {
    const auto side = static_cast<WireSide>(value);

    if (side == WireSide::Buy) {
        return Side::Buy;
    }

    if (side == WireSide::Sell) {
        return Side::Sell;
    }

    return std::nullopt;
}

} // namespace exchange::protocol

