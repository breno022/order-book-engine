#pragma once

#include "types.hpp"

namespace orderbook {
    class OrderBook {
    public:
        /*
        Places an order in the book at the given price and side without matching it, even if the price crosses
        Fails when the order cannot be placed (e.g. invalid price, quantity, or orderId already exists)
        */
        [[nodiscard]] auto AddResting(OrderId orderId, Price price, Quantity quantity, Side side) -> Result;
    };
} // namespace orderbook