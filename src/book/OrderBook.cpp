#include "book/OrderBook.hpp"

#include <algorithm>
#include <utility>

namespace exchange::book {

OrderBook::OrderBook(std::string symbol)
    : bookSymbol(std::move(symbol)) {
}

bool OrderBook::add(Order order) {
    if (order.id == 0
        || order.symbol != bookSymbol
        || order.price <= 0
        || order.quantity <= 0
        || contains(order.id)) {
        return false;
    }

    match(order);

    if (order.quantity > 0) {
        rest(order);
    }

    return true;
}

bool OrderBook::cancel(std::uint64_t orderId) {
    const auto locationIt = locations.find(orderId);
    if (locationIt == locations.end()) {
        return false;
    }

    eraseAt(locationIt);
    return true;
}

bool OrderBook::modify(std::uint64_t orderId, int newQuantity) {
    const auto locationIt = locations.find(orderId);
    if (locationIt == locations.end() || newQuantity <= 0) {
        return false;
    }

    locationIt->second.orderIt->quantity = newQuantity;
    return true;
}

bool OrderBook::contains(std::uint64_t orderId) const {
    return locations.find(orderId) != locations.end();
}

const std::string& OrderBook::symbol() const {
    return bookSymbol;
}

std::optional<int> OrderBook::bestBid() const {
    if (bids.empty()) {
        return std::nullopt;
    }

    return bids.begin()->first;
}

std::optional<int> OrderBook::bestAsk() const {
    if (asks.empty()) {
        return std::nullopt;
    }

    return asks.begin()->first;
}

std::size_t OrderBook::size() const {
    return locations.size();
}

const std::vector<Trade>& OrderBook::trades() const {
    return executedTrades;
}

std::vector<Trade> OrderBook::takeTrades() {
    std::vector<Trade> trades = std::move(executedTrades);
    executedTrades.clear();
    return trades;
}

void OrderBook::clearTrades() {
    executedTrades.clear();
}

void OrderBook::match(Order& incoming) {
    if (incoming.side == Side::Buy) {
        matchBuy(incoming);
    } else {
        matchSell(incoming);
    }
}

void OrderBook::matchBuy(Order& incoming) {
    while (incoming.quantity > 0 && !asks.empty()) {
        auto bestAskIt = asks.begin();
        if (bestAskIt->first > incoming.price) {
            return;
        }

        matchAskLevel(incoming, bestAskIt);
    }
}

void OrderBook::matchSell(Order& incoming) {
    while (incoming.quantity > 0 && !bids.empty()) {
        auto bestBidIt = bids.begin();
        if (bestBidIt->first < incoming.price) {
            return;
        }

        matchBidLevel(incoming, bestBidIt);
    }
}

void OrderBook::matchAskLevel(Order& incoming, AskLevels::iterator levelIt) {
    OrderList& level = levelIt->second;

    while (incoming.quantity > 0 && !level.empty()) {
        Order& resting = level.front();
        const int tradedQuantity = std::min(incoming.quantity, resting.quantity);

        executedTrades.push_back(Trade{
            resting.id,
            incoming.id,
            bookSymbol,
            resting.price,
            tradedQuantity
        });

        incoming.quantity -= tradedQuantity;
        resting.quantity -= tradedQuantity;

        if (resting.quantity == 0) {
            locations.erase(resting.id);
            level.pop_front();
        }
    }

    if (level.empty()) {
        asks.erase(levelIt);
    }
}

void OrderBook::matchBidLevel(Order& incoming, BidLevels::iterator levelIt) {
    OrderList& level = levelIt->second;

    while (incoming.quantity > 0 && !level.empty()) {
        Order& resting = level.front();
        const int tradedQuantity = std::min(incoming.quantity, resting.quantity);

        executedTrades.push_back(Trade{
            resting.id,
            incoming.id,
            bookSymbol,
            resting.price,
            tradedQuantity
        });

        incoming.quantity -= tradedQuantity;
        resting.quantity -= tradedQuantity;

        if (resting.quantity == 0) {
            locations.erase(resting.id);
            level.pop_front();
        }
    }

    if (level.empty()) {
        bids.erase(levelIt);
    }
}

void OrderBook::rest(const Order& order) {
    if (order.side == Side::Buy) {
        OrderList& level = bids[order.price];
        level.push_back(order);
        locations[order.id] = OrderLocation{order.side, order.price, std::prev(level.end())};
    } else {
        OrderList& level = asks[order.price];
        level.push_back(order);
        locations[order.id] = OrderLocation{order.side, order.price, std::prev(level.end())};
    }
}

void OrderBook::eraseAt(std::unordered_map<std::uint64_t, OrderLocation>::iterator locationIt) {
    const OrderLocation location = locationIt->second;

    if (location.side == Side::Buy) {
        auto levelIt = bids.find(location.price);
        levelIt->second.erase(location.orderIt);

        if (levelIt->second.empty()) {
            bids.erase(levelIt);
        }
    } else {
        auto levelIt = asks.find(location.price);
        levelIt->second.erase(location.orderIt);

        if (levelIt->second.empty()) {
            asks.erase(levelIt);
        }
    }

    locations.erase(locationIt);
}

} // namespace exchange::book

