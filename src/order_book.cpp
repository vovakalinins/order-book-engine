#include "../include/order_book.hpp"
#include <list>
#include <algorithm>

OrderBook::OrderBook() {}

std::vector<Trade> OrderBook::add_order(Order order)
{
    std::vector<Trade> trades;

    if (order.side == BUY)
    {
        if (order.price >= best_ask())
        {
            while (order.quantity > 0 && order.price >= best_ask())
            {
                auto price_level_it = asks_.begin();
                auto &price_level = price_level_it->second;
                auto &fifo = price_level.orders;
                auto order_it = fifo.begin();
                auto &resting_order = *order_it;

                uint64_t match_qty = std::min(order.quantity, resting_order.quantity);

                Trade t;
                t.price = resting_order.price;
                t.quantity = match_qty;
                t.maker_order_id = resting_order.order_id;
                t.taker_order_id = order.order_id;
                t.timestamp = order.timestamp;
                trades.push_back(t);

                order.quantity -= match_qty;
                resting_order.quantity -= match_qty;
                price_level.total_volume -= match_qty;

                if (resting_order.quantity == 0)
                {
                    uint64_t resting_id = resting_order.order_id;
                    fifo.erase(order_it);
                    order_map_.erase(resting_id);

                    if (fifo.empty())
                    {
                        asks_.erase(price_level_it);
                    }
                }
            }
        }
    }
    else
    {
        if (order.price <= best_bid())
        {
            while (order.quantity > 0 && order.price <= best_bid())
            {
            }
        }
        else
        {
            auto &pl = bids_[order.price];
        }
    }
};

void OrderBook::cancel_order(uint64_t order_id) {

};

uint64_t OrderBook::best_bid() const
{
    if (bids_.empty())
        return 0;
    return bids_.begin()->first;
}

uint64_t OrderBook::best_ask() const
{
    if (asks_.empty())
        return UINT64_MAX;
    return asks_.begin()->first;
}

void OrderBook::match(Order &order, std::vector<Trade> &trades)
{
}

struct OrderBook::PriceLevel
{
    std::list<Order> orders;
    uint64_t total_volume;
};

struct OrderBook::OrderLocation
{
    std::map<uint64_t, PriceLevel>::iterator price_level_it;
    std::list<Order>::iterator order_it;
    OrderSide side;
    uint64_t remaining_quantity;
};