#include "book/OrderBook.hpp"

#include <cassert>

int orderBookTests() {
    exchange::book::OrderBook book("AAPL");

    assert(book.add(exchange::Order{1, exchange::Side::Buy, "AAPL", 100, 10}));
    assert(book.add(exchange::Order{2, exchange::Side::Buy, "AAPL", 101, 5}));
    assert(book.add(exchange::Order{3, exchange::Side::Sell, "AAPL", 105, 7}));
    assert(book.bestBid() == 101);
    assert(book.bestAsk() == 105);
    assert(book.size() == 3);

    assert(book.modify(1, 12));
    assert(!book.modify(99, 1));
    assert(!book.modify(1, 0));

    assert(book.cancel(2));
    assert(book.bestBid() == 100);
    assert(!book.cancel(99));

    book.clearTrades();
    assert(book.add(exchange::Order{4, exchange::Side::Buy, "AAPL", 106, 3}));
    assert(book.trades().size() == 1);
    assert(book.trades()[0].restingOrderId == 3);
    assert(book.trades()[0].incomingOrderId == 4);
    assert(book.trades()[0].symbol == "AAPL");
    assert(book.trades()[0].price == 105);
    assert(book.trades()[0].quantity == 3);
    assert(book.bestAsk() == 105);

    book.clearTrades();
    assert(book.add(exchange::Order{5, exchange::Side::Buy, "AAPL", 105, 10}));
    assert(book.trades().size() == 1);
    assert(book.trades()[0].quantity == 4);
    assert(!book.bestAsk());
    assert(book.bestBid() == 105);

    assert(!book.add(exchange::Order{5, exchange::Side::Sell, "AAPL", 200, 1}));
    assert(!book.add(exchange::Order{6, exchange::Side::Sell, "MSFT", 200, 1}));
    assert(!book.add(exchange::Order{7, exchange::Side::Sell, "AAPL", 200, 0}));

    return 0;
}

