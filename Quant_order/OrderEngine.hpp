#ifndef ORDER_ENGINE_HPP
#define ORDER_ENGINE_HPP

#pragma once
#include "Order.hpp"
#include "OrderBook.hpp"


// Order engine
class OrderEngine {
public:
	OrderBook orderBook;

	OrderEngine() = default;

	void simulateTrading();

	std::shared_ptr<Order> generateRandom();

	void processOrderInParallel(const std::vector<std::shared_ptr<Order>>& orderVec);

	void processOrder(const std::shared_ptr<Order>& order);

	void executeMarketOrder(const std::shared_ptr<Order>& order);

	void executeLimitOrder(const std::shared_ptr<Order>& order);

	void printOrderBookStatus();

	~OrderEngine() = default;

};

#endif