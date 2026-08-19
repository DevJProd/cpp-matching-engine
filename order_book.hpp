#pragma once
#include "order.hpp"
#include <map>            // bids, asks
#include <unordered_map>  // orderIndex
#include <functional>     // std::greater<> para el comparador de bids

struct Fill {
    uint64_t taker_order_id;
    uint64_t taker_account_id;
    Side     taker_side;

    uint64_t maker_order_id;
    uint64_t maker_account_id;

    Price    price;
    uint64_t quantity;
};

class OrderBook {

    private:
    std::map<Price, PriceLevel, std::greater<>> bids; // begin() = mejor bid (precio más alto)
    std::map<Price, PriceLevel> asks;                  // begin() = mejor ask (precio más bajo)
    std::unordered_map<uint64_t, OrderLocation> orderIndex;


    public:    
    std::vector<Fill> addOrder(Order order);
    void cancelOrder(uint64_t orderId);
};