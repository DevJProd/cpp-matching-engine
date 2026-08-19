#include "matching_engine.hpp"
#include <iostream>


void MatchingEngine::register_symbol(const std::string& symbol){
    books_.try_emplace(symbol);
}

bool MatchingEngine::add_order(const std::string& symbol, Order order){
    auto it = books_.find(symbol);
    if (it == books_.end()) {
        std::cout << "Symbol not found: " << symbol << std::endl;
        return false;
    }

    std::vector<Fill> fills = it->second.addOrder(order);
    // El lock_guard de SymbolBook ya se liberó (murió al salir de addOrder),
    // así que esto no compite con el mutex del symbol book, solo con el suyo propio.
    apply_fills_to_positions(fills);

    return true;
    
}

void MatchingEngine::apply_fills_to_positions(const std::vector<Fill>& fills) {
    if (fills.empty()) return;

    std::lock_guard<std::mutex> lock(positions_mutex_);
    for (const auto& fill : fills) {
        positions_[fill.taker_account_id].apply_fill(fill.taker_side, fill.price, fill.quantity);
        positions_[fill.maker_account_id].apply_fill(opposite(fill.taker_side), fill.price, fill.quantity);
    }
}

bool MatchingEngine::cancel_order(const std::string& symbol, uint64_t orderId){
    auto it = books_.find(symbol);
    if (it == books_.end()) {
        std::cout << "Symbol not found: " << symbol << std::endl;
        return false;
    }
    it->second.cancelOrder(orderId);
    return true;
}

uint64_t MatchingEngine::generate_id() {
    return next_order_id.fetch_add(1, std::memory_order_relaxed);
}

Price MatchingEngine::unrealized_pnl(uint64_t account_id, Price mark_price) const {
    std::lock_guard<std::mutex> lock(positions_mutex_);
    auto it = positions_.find(account_id);
    if (it == positions_.end()) return 0;
    return it->second.unrealized_pnl(mark_price);
}

Price MatchingEngine::realized_pnl(uint64_t account_id) const {
    std::lock_guard<std::mutex> lock(positions_mutex_);
    auto it = positions_.find(account_id);
    if (it == positions_.end()) return 0;
    return it->second.realized_pnl();
}

int64_t MatchingEngine::net_position(uint64_t account_id) const {
    std::lock_guard<std::mutex> lock(positions_mutex_);
    auto it = positions_.find(account_id);
    if (it == positions_.end()) return 0;
    return it->second.net_quantity();
}