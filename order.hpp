#pragma once
#include <cstdint>   // uint64_t, int64_t
#include <list>      // std::list (usado dentro de PriceLevel y OrderLocation::it)
#include <cmath>     // std::round (para to_ticks)

enum class Side { Buy, Sell };
using Price = int64_t;

inline Side opposite(Side s) {
    return (s == Side::Buy) ? Side::Sell : Side::Buy;
}

struct Order {
    uint64_t id;
    uint64_t account_id;
    Price price;
    uint64_t quantity;
    Side side;
};

struct PriceLevel {
    std::list<Order> orders;   // FIFO: front() = la más antigua (price-time priority)
    uint64_t totalQuantity = 0;
};

// Para poder cancelar una orden en O(1) sin recorrer el libro entero
struct OrderLocation {
    std::list<Order>::iterator it;
    Price price;
    Side side;
};

inline Price to_ticks(double human_price) {
    return static_cast<Price>(std::round(human_price * 100)); // 1 tick = 0.01
}