#pragma once
#include "order_book.hpp"
#include <mutex>
#include <vector>


class SymbolBook {
    private:
        OrderBook orderBook;
        mutable std::mutex mutex_;

    public:
        std::vector<Fill> addOrder(Order order);
        void cancelOrder(uint64_t orderId);
};