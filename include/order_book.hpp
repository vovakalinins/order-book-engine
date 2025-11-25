#include "order.hpp"
#include "trade.hpp"
#include <vector>
#include <map>
#include <unordered_map>

class OrderBook
{
public:
    OrderBook();

    OrderBook(const OrderBook &) = delete;
    OrderBook &operator=(const OrderBook &) = delete;
    
    OrderBook(OrderBook &&) = delete;
    OrderBook &operator=(OrderBook &&) = delete;

    std::vector<Trade> add_order(Order order);

    void cancel_order(uint64_t order_id);

    uint64_t best_bid() const;

    uint64_t best_ask() const;

private:
    struct PriceLevel;
    struct OrderLocation;

    void match(Order &order, std::vector<Trade> &trades);

    std::map<uint64_t, PriceLevel, std::greater<>> bids_;
    std::map<uint64_t, PriceLevel> asks_;
    std::unordered_map<uint64_t, OrderLocation> order_map_;
};