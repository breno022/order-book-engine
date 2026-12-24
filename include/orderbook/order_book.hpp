#pragma once

#include "types.hpp"

namespace orderbook {
    class OrderBook {
    public:
        /*
        Places an order in the book at the given price and side, at the back of the queue for
        that price. Never matches, even if the price crosses the other side.
        Returns:
            Ok               - the order is now resting in the book
            InvalidPrice     - price is zero or negative
            InvalidQuantity  - quantity is zero or negative
            DuplicateOrderId - an order with this orderId is already in the book
        */
        [[nodiscard]] auto AddResting(OrderId orderId, Price price, Quantity quantity, Side side) -> Result;

        /*
        Removes the whole order from the book.
        Returns:
            Ok           - the order was removed
            UnknownOrder - no order with this orderId is in the book
        */
        [[nodiscard]] auto Cancel(OrderId orderId) -> Result;

        /*
        Makes the order smaller by the given quantity. No trade happens.
        The order keeps its position in the queue.
        The quantity must be less than the order's remaining size: Reduce never removes an
        order, use Cancel for that.
        Returns:
            Ok              - the order's remaining size went down by quantity
            UnknownOrder    - no order with this orderId is in the book
            InvalidQuantity - quantity is zero, negative, or not less than the remaining size
        */
        [[nodiscard]] auto Reduce(OrderId orderId, Quantity quantity) -> Result;

        /*
        Fills the given quantity of a resting order because a trade happened against it.
        A partial fill keeps the order's position in the queue. A fill for the whole remaining
        size removes the order from the book.
        Returns:
            Ok              - the quantity was filled
            UnknownOrder    - no order with this orderId is in the book
            InvalidQuantity - quantity is zero, negative, or more than the remaining size
        */
        [[nodiscard]] auto Execute(OrderId orderId, Quantity quantity) -> Result;
    };
} // namespace orderbook
