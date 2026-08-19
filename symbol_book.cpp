#include "symbol_book.hpp"

std::vector<Fill> SymbolBook::addOrder(Order order) {
    std::lock_guard<std::mutex> lock(mutex_);
    return orderBook.addOrder(order);
}

void SymbolBook::cancelOrder(uint64_t orderId) {
    std::lock_guard<std::mutex> lock(mutex_);
    orderBook.cancelOrder(orderId);
}
