#pragma once
#include "order.hpp"
#include <cstdlib>

// Posición neta de una cuenta en UN símbolo.
// net_qty > 0 = long, < 0 = short, == 0 = flat.
class Position {
    
public:
    void apply_fill(Side fill_side, Price price, uint64_t qty) {
        const int64_t signed_qty = (fill_side == Side::Buy) ? (int64_t)qty : -(int64_t)qty;

        const bool same_direction =
            (net_qty_ >= 0 && signed_qty >= 0) || (net_qty_ <= 0 && signed_qty <= 0);

        if (net_qty_ == 0 || same_direction) {
            // Abriendo o aumentando: recalcular precio medio ponderado.
            const uint64_t abs_old = std::abs(net_qty_);
            const uint64_t abs_new = std::abs(signed_qty);
            const uint64_t abs_total = abs_old + abs_new;

            avg_entry_price_ = (abs_total == 0)
                ? 0
                : (avg_entry_price_ * (int64_t)abs_old + price * (int64_t)abs_new) / (int64_t)abs_total;

            net_qty_ += signed_qty;
        } else {
            // Reduciendo / cerrando / flipeando.
            const uint64_t closing_qty = std::min((uint64_t)std::abs(net_qty_), (uint64_t)std::abs(signed_qty));

            Price realized_this_fill;
            if (net_qty_ > 0) {
                realized_this_fill = (price - avg_entry_price_) * (int64_t)closing_qty; // long cerrando con venta
            } else {
                realized_this_fill = (avg_entry_price_ - price) * (int64_t)closing_qty; // short cerrando con compra
            }
            realized_pnl_ += realized_this_fill;

            net_qty_ += signed_qty;

            if (net_qty_ != 0 && (uint64_t)std::abs(signed_qty) > closing_qty) {
                avg_entry_price_ = price; // flip: el remanente abre en dirección contraria
            } else if (net_qty_ == 0) {
                avg_entry_price_ = 0;
            }
        }
    }

    [[nodiscard]] int64_t net_quantity() const noexcept { return net_qty_; }
    [[nodiscard]] Price avg_entry_price() const noexcept { return avg_entry_price_; }
    [[nodiscard]] Price realized_pnl() const noexcept { return realized_pnl_; }

    [[nodiscard]] Price unrealized_pnl(Price mark_price) const noexcept {
        if (net_qty_ == 0) return 0;
        return (mark_price - avg_entry_price_) * net_qty_;
    }

private:
    int64_t net_qty_ = 0;
    Price avg_entry_price_ = 0;
    Price realized_pnl_ = 0;
};