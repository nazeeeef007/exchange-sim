#pragma once
/**
 * @file Types.hpp
 *
 * Core domain types for the exchange simulator.
 *
 * This is the first real project header. Keep domain types small, explicit,
 * and dependency-light because nearly every module will include them.
 */
#include <cstdint>
#include <string>

namespace exchange {

enum class Side {
    Buy,
    Sell
};

struct Order {
    std::uint64_t id = 0;
    Side side = Side::Buy;
    std::string symbol;
    int price = 0;
    int quantity = 0;
};

struct Trade {
    std::uint64_t restingOrderId = 0;
    std::uint64_t incomingOrderId = 0;
    std::string symbol;
    int price = 0;
    int quantity = 0;
};

} // namespace exchange

