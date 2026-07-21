#include "engine/MatchingEngine.hpp"

#include <utility>

namespace exchange::engine {

CommandResult MatchingEngine::apply(const protocol::Command& command) {
    return std::visit(
        [this](const auto& typedCommand) {
            return this->apply(typedCommand);
        },
        command
    );
}

std::optional<int> MatchingEngine::bestBid(const std::string& symbol) const {
    const book::OrderBook* book = findBookForSymbol(symbol);
    if (book == nullptr) {
        return std::nullopt;
    }

    return book->bestBid();
}

std::optional<int> MatchingEngine::bestAsk(const std::string& symbol) const {
    const book::OrderBook* book = findBookForSymbol(symbol);
    if (book == nullptr) {
        return std::nullopt;
    }

    return book->bestAsk();
}

bool MatchingEngine::contains(std::uint64_t orderId) const {
    for (const auto& [symbol, book] : books) {
        (void)symbol;
        if (book.contains(orderId)) {
            return true;
        }
    }

    return false;
}

std::size_t MatchingEngine::bookCount() const {
    return books.size();
}

CommandResult MatchingEngine::apply(const protocol::AddCommand& command) {
    book::OrderBook& book = getOrCreateBook(command.order.symbol);

    if (!book.add(command.order)) {
        return CommandResult{CommandStatus::Rejected, {}};
    }

    return CommandResult{CommandStatus::Accepted, book.takeTrades()};
}

CommandResult MatchingEngine::apply(const protocol::CancelCommand& command) {
    book::OrderBook* book = findBookForOrder(command.orderId);
    if (book == nullptr || !book->cancel(command.orderId)) {
        return CommandResult{CommandStatus::Rejected, {}};
    }

    return CommandResult{CommandStatus::Accepted, {}};
}

CommandResult MatchingEngine::apply(const protocol::ModifyCommand& command) {
    book::OrderBook* book = findBookForOrder(command.orderId);
    if (book == nullptr || !book->modify(command.orderId, command.newQuantity)) {
        return CommandResult{CommandStatus::Rejected, {}};
    }

    return CommandResult{CommandStatus::Accepted, {}};
}

book::OrderBook& MatchingEngine::getOrCreateBook(const std::string& symbol) {
    auto [bookIt, inserted] = books.try_emplace(symbol, symbol);
    (void)inserted;
    return bookIt->second;
}

book::OrderBook* MatchingEngine::findBookForOrder(std::uint64_t orderId) {
    for (auto& [symbol, book] : books) {
        (void)symbol;
        if (book.contains(orderId)) {
            return &book;
        }
    }

    return nullptr;
}

const book::OrderBook* MatchingEngine::findBookForSymbol(const std::string& symbol) const {
    const auto bookIt = books.find(symbol);
    if (bookIt == books.end()) {
        return nullptr;
    }

    return &bookIt->second;
}

} // namespace exchange::engine
