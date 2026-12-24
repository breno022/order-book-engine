#pragma once

#include <cstdint>

namespace orderbook {

using Price = std::int64_t; // integer ticks, LOBSTER tick is $0.0001
using Quantity = std::int64_t; // integer shares
using OrderId = std::uint64_t; // unique order identifier

enum class OrderType : std::uint8_t {
    Limit,
    Market
};

enum class Side : std::uint8_t {
    Buy,
    Sell
};

enum class Result : std::uint8_t {
    Ok,
    InvalidPrice,
    InvalidQuantity,
    DuplicateOrderId,
    UnknownOrder
};

} // namespace orderbook