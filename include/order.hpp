#include <stdint.h>

struct Order {
    uint64_t order_id;
    enum OrderSide side;
    uint64_t price;
    uint64_t quantity;
    uint64_t timestamp;
    enum OrderType type;
};

enum OrderType {
    MARKET,
    LIMIT,
    STOP,
    STOP_LIMIT,
};

enum OrderState {
    NEW,
    PARTIALLY_FILLED,
    FILLED,
    CANCELED,
};

enum OrderSide {
    BUY,
    SELL
};