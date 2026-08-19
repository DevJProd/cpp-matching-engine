#include "matching_engine.hpp"
#include <iostream>

int main() {
    MatchingEngine engine;
    engine.register_symbol("BTC-USD");

    // cuenta 100 = vendedor_A, cuenta 200 = vendedor_B, cuenta 300 = tú (comprador)
    engine.add_order("BTC-USD", {engine.generate_id(), 100, to_ticks(649.00), 40, Side::Sell}); // 0.4 BTC @ 649.00
    engine.add_order("BTC-USD", {engine.generate_id(), 200, to_ticks(650.00), 60, Side::Sell}); // 0.6 BTC @ 650.00

    std::cout << "-- ahora compras 1.0 BTC a mercado --\n";
    engine.add_order("BTC-USD", {engine.generate_id(), 300, to_ticks(999.00), 100, Side::Buy}); // debería generar 2 fills

    Price mark = to_ticks(660.00);
    std::cout << "\n-- estado tras el trade --\n";
    std::cout << "Tu posicion neta (cuenta 300): " << engine.net_position(300) << "\n";
    std::cout << "Tu PnL no realizado @ mark=660: " << engine.unrealized_pnl(300, mark) << " ticks\n";
    std::cout << "Vendedor_A posicion neta (cuenta 100): " << engine.net_position(100) << "\n";
    std::cout << "Vendedor_B posicion neta (cuenta 200): " << engine.net_position(200) << "\n";

    std::cout << "\n-- ahora vendes la mitad, cerrando parte de tu posicion --\n";
    engine.add_order("BTC-USD", {engine.generate_id(), 400, to_ticks(655.00), 50, Side::Buy});  // comprador nuevo pone bid
    engine.add_order("BTC-USD", {engine.generate_id(), 300, to_ticks(655.00), 50, Side::Sell}); // tú vendes 0.5, cruza con ese bid

    std::cout << "Tu posicion neta tras vender la mitad: " << engine.net_position(300) << "\n";
    std::cout << "Tu PnL REALIZADO tras cerrar parte: " << engine.realized_pnl(300) << " ticks\n";

    return 0;
}