#include "order_book.hpp"
#include <algorithm>  // std::min
#include <iostream>   // std::cout (los TRADE logs)

std::vector<Fill> OrderBook::addOrder(Order order) {
    std::vector<Fill> fills;
    if (order.side == Side::Buy) {
        while (order.quantity > 0 && !asks.empty() && asks.begin()->first <= order.price) {
            auto it = asks.begin();
            auto& bestAskLevel = it->second;
            auto& restingOrder = bestAskLevel.orders.front();

            uint64_t executedQty = std::min(order.quantity, restingOrder.quantity);
            order.quantity -= executedQty;
            restingOrder.quantity -= executedQty;

            std::cout << "TRADE: " << executedQty << " @ " << it->first
                    << " (buy id=" << order.id << " vs resting id=" << restingOrder.id << ")\n";

            
            fills.push_back(Fill{
                order.id, order.account_id, order.side,
                restingOrder.id, restingOrder.account_id,
                it->first, executedQty
            });

            if (restingOrder.quantity == 0) {
                orderIndex.erase(restingOrder.id);
                bestAskLevel.orders.pop_front();
            }

            if (bestAskLevel.orders.empty()) {
                asks.erase(it);                  // AQUÍ el fix: fuera el nivel fantasma
            }
        }

        if (order.quantity > 0) {
            auto& level = bids[order.price];        // crea el nivel si no existe
            level.orders.push_back(order);           // inserta al final
            auto it = std::prev(level.orders.end()); // iterador a la orden recién insertada

            orderIndex[order.id] = OrderLocation{it, order.price, order.side};
        }
    } else { // Side::Sell
        // TODO: simétrico al caso Buy, pero comparando contra bids
        while(order.quantity > 0 && !bids.empty() && bids.begin()->first >= order.price)
        {
            auto it = bids.begin();
            auto& bestBidLevel = it->second;
            auto& restingOrder = bestBidLevel.orders.front();

            uint64_t executedQty = std::min(order.quantity, restingOrder.quantity);
            order.quantity -= executedQty;
            restingOrder.quantity -= executedQty;

            std::cout << "TRADE: " << executedQty << " @ " << it->first
                    << " (sell id=" << order.id << " vs resting id=" << restingOrder.id << ")\n";

            fills.push_back(Fill{
                order.id, order.account_id, order.side,
                restingOrder.id, restingOrder.account_id,
                it->first, executedQty
            });
            if (restingOrder.quantity == 0) {
                orderIndex.erase(restingOrder.id);
                bestBidLevel.orders.pop_front();
            }

            if(bestBidLevel.orders.empty()) {
                bids.erase(it);                  // AQUÍ el fix: fuera el nivel fantasma
            }
        }

        if (order.quantity > 0) {
            auto& level = asks[order.price];         // crea el nivel si no existe
            level.orders.push_back(order);            // inserta al final
            auto it = std::prev(level.orders.end());  // iterador a la orden recién insertada

            orderIndex[order.id] = OrderLocation{it, order.price, order.side};
        }
    }

    return fills;

}

void OrderBook::cancelOrder(uint64_t orderId){
    auto it = orderIndex.find(orderId);

    if (it != orderIndex.end()) {

        const auto& loc = it->second;

        if (loc.side == Side::Buy) {

            auto level_it = bids.find(loc.price);

            if (level_it != bids.end()) {          

                level_it->second.orders.erase(loc.it);

                if (level_it->second.orders.empty()) {

                    bids.erase(level_it);
                }
            }
        } else {
            auto level_it = asks.find(loc.price);

            if (level_it != asks.end()) {

                level_it->second.orders.erase(loc.it);

                if (level_it->second.orders.empty()) {

                    asks.erase(level_it);
                }
            }
        }
        orderIndex.erase(it);
    }
}