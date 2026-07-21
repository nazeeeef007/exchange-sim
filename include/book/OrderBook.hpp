#pragma once
/**
 * @file OrderBook.hpp
 *
 * Price-time-priority order book for one symbol.
 *
 * The book stores buy orders in highest-price-first order and sell orders in
 * lowest-price-first order. Orders at the same price keep FIFO priority.
 */
#include "domain/Types.hpp"

#include <cstdint>
#include <list>
#include <map>
#include <optional>
#include <string>
#include <unordered_map>
#include <vector>

namespace exchange::book {

class OrderBook {
public:
    explicit OrderBook(std::string symbol);

    bool add(Order order);
    bool cancel(std::uint64_t orderId);
    bool modify(std::uint64_t orderId, int newQuantity);

    bool contains(std::uint64_t orderId) const;
    const std::string& symbol() const;
    std::optional<int> bestBid() const;
    std::optional<int> bestAsk() const;
    std::size_t size() const;

    const std::vector<Trade>& trades() const;
    std::vector<Trade> takeTrades();
    void clearTrades();

private:
    using OrderList = std::list<Order>;
    using BidLevels = std::map<int, OrderList, std::greater<int>>;
    using AskLevels = std::map<int, OrderList>;

    struct OrderLocation {
        Side side = Side::Buy;
        int price = 0;
        OrderList::iterator orderIt;
    };

    void match(Order& incoming);
    void matchBuy(Order& incoming);
    void matchSell(Order& incoming);
    void matchAskLevel(Order& incoming, AskLevels::iterator levelIt);
    void matchBidLevel(Order& incoming, BidLevels::iterator levelIt);
    void rest(const Order& order);
    void eraseAt(std::unordered_map<std::uint64_t, OrderLocation>::iterator locationIt);

    std::string bookSymbol;
    BidLevels bids;
    AskLevels asks;
    std::unordered_map<std::uint64_t, OrderLocation> locations;
    std::vector<Trade> executedTrades;
};

} // namespace exchange::book

