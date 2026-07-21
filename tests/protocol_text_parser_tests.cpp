#include "protocol/BinaryParser.hpp"
#include "protocol/TextParser.hpp"

#include <cassert>
#include <cstdint>
#include <vector>

namespace {

template<typename T>
const T* getIf(const exchange::protocol::Command& command) {
    return std::get_if<T>(&command);
}

} // namespace

int protocolTextParserTests() {
    const exchange::protocol::TextParser parser;

    const auto add = parser.parseLine("ADD 1 BUY AAPL 100 50");
    assert(add);

    const auto* addCommand = getIf<exchange::protocol::AddCommand>(*add);
    assert(addCommand != nullptr);
    assert(addCommand->order.id == 1);
    assert(addCommand->order.side == exchange::Side::Buy);
    assert(addCommand->order.symbol == "AAPL");
    assert(addCommand->order.price == 100);
    assert(addCommand->order.quantity == 50);

    const auto cancel = parser.parseLine("CANCEL 1");
    assert(cancel);
    const auto* cancelCommand = getIf<exchange::protocol::CancelCommand>(*cancel);
    assert(cancelCommand != nullptr);
    assert(cancelCommand->orderId == 1);

    const auto modify = parser.parseLine("MODIFY 1 25");
    assert(modify);
    const auto* modifyCommand = getIf<exchange::protocol::ModifyCommand>(*modify);
    assert(modifyCommand != nullptr);
    assert(modifyCommand->orderId == 1);
    assert(modifyCommand->newQuantity == 25);

    assert(!parser.parseLine(""));
    assert(!parser.parseLine("ADD 0 BUY AAPL 100 50"));
    assert(!parser.parseLine("ADD 1 HOLD AAPL 100 50"));
    assert(!parser.parseLine("ADD 1 BUY AAPL -1 50"));
    assert(!parser.parseLine("ADD 1 BUY AAPL 100 0"));
    assert(!parser.parseLine("ADD 1 BUY AAPL 100 50 EXTRA"));
    assert(!parser.parseLine("CANCEL 0"));
    assert(!parser.parseLine("MODIFY 1 0"));
    assert(!parser.parseLine("UNKNOWN 1"));

    const exchange::protocol::BinaryParser binaryParser;
    const std::vector<std::uint8_t> addBytes = {
        1,
        0, 0, 0, 0, 0, 0, 0, 10,
        1,
        4,
        'A', 'A', 'P', 'L',
        0, 0, 0, 100,
        0, 0, 0, 50
    };

    const auto binaryAdd = binaryParser.parse(addBytes.data(), addBytes.size());
    assert(binaryAdd);

    const auto* binaryAddCommand = getIf<exchange::protocol::AddCommand>(*binaryAdd);
    assert(binaryAddCommand != nullptr);
    assert(binaryAddCommand->order.id == 10);
    assert(binaryAddCommand->order.side == exchange::Side::Buy);
    assert(binaryAddCommand->order.symbol == "AAPL");
    assert(binaryAddCommand->order.price == 100);
    assert(binaryAddCommand->order.quantity == 50);

    const std::vector<std::uint8_t> cancelBytes = {
        2,
        0, 0, 0, 0, 0, 0, 0, 10
    };
    const auto binaryCancel = binaryParser.parse(cancelBytes.data(), cancelBytes.size());
    assert(binaryCancel);
    const auto* binaryCancelCommand = getIf<exchange::protocol::CancelCommand>(*binaryCancel);
    assert(binaryCancelCommand != nullptr);
    assert(binaryCancelCommand->orderId == 10);

    const std::vector<std::uint8_t> modifyBytes = {
        3,
        0, 0, 0, 0, 0, 0, 0, 10,
        0, 0, 0, 25
    };
    const auto binaryModify = binaryParser.parse(modifyBytes.data(), modifyBytes.size());
    assert(binaryModify);
    const auto* binaryModifyCommand = getIf<exchange::protocol::ModifyCommand>(*binaryModify);
    assert(binaryModifyCommand != nullptr);
    assert(binaryModifyCommand->orderId == 10);
    assert(binaryModifyCommand->newQuantity == 25);

    assert(!binaryParser.parse(nullptr, addBytes.size()));
    assert(!binaryParser.parse(addBytes.data(), addBytes.size() - 1));
    assert(!binaryParser.parse(cancelBytes.data(), cancelBytes.size() - 1));

    return 0;
}
