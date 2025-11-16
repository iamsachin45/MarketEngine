#ifndef ORDER_HPP
#define ORDER_HPP

#include "stdint.h"
#include <vector>
#include <memory>
#include <algorithm>  

enum OrderType { MARKET = 0, LIMIT = 1 };
enum OrderSide {BUY=0, SELL=1};

static int id = 1;

class Order {
public:
	uint64_t quantity;
	double price;
	size_t id;
	OrderType oType;
	OrderSide oSide;

	Order(OrderType oT, OrderSide oS, uint64_t quantity, double price);

	~Order() = default;

};

#endif