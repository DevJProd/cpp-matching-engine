#pragma once
#include "symbol_book.hpp"
#include "position.hpp"
#include <unordered_map>
#include <string>
#include <atomic>
#include <mutex>

class MatchingEngine {
private:
    std::unordered_map<std::string, SymbolBook> books_;
    std::atomic<uint64_t> next_order_id{1};

    // Simplificación deliberada: UNA posición por cuenta, no por (cuenta, símbolo)
    // -- válido mientras solo operes un símbolo. Documentar como limitación conocida.
    std::unordered_map<uint64_t, Position> positions_;
    mutable std::mutex positions_mutex_;  // separado del mutex de cada SymbolBook

    void apply_fills_to_positions(const std::vector<Fill>& fills);

public:
    void register_symbol(const std::string& symbol);
    bool add_order(const std::string& symbol, Order order);
    bool cancel_order(const std::string& symbol, uint64_t orderId);
    uint64_t generate_id();

    Price unrealized_pnl(uint64_t account_id, Price mark_price) const;
    Price realized_pnl(uint64_t account_id) const;
    int64_t net_position(uint64_t account_id) const;
};