#include "stdio.h"
#include "Order.hpp"
#include "OrderEngine.hpp"
#include <vector>
#include <memory>
#include <random>
#include <thread>
#include <iostream>
#include <cstdlib>
#include <mutex>

//static int id = 1;

// Generate random order
std::shared_ptr<Order> OrderEngine::generateRandom() {
	
	const OrderSide& oSide = (rand() % 2 == 0) ? OrderSide::BUY : OrderSide::SELL;
	const OrderType& oType = (rand() % 2 == 0) ? OrderType::LIMIT : OrderType::MARKET;

	double price = (rand() % 1000) * 100.0 + 100.0;

	uint64_t quantity = (rand() % 100) + 1;

	return std::make_shared<Order>(oType, oSide, quantity, price);
}

void OrderEngine::simulateTrading() {
	// Now create 10k orders with random values
	std::vector<std::shared_ptr<Order>> orderVec;
	orderVec.reserve(10000);
	for (int i = 0;i < 10000;i++) {
		orderVec.emplace_back(generateRandom());
	}

	// Now you got the order vector
	// Execute in chunks
	processOrderInParallel(orderVec);
	printOrderBookStatus();

}

void OrderEngine::processOrderInParallel(const std::vector<std::shared_ptr<Order>>& orderVec) {

	const int& num_threads = std::thread::hardware_concurrency();

	std::vector<std::thread> threads;

	auto process_chunk = [&](const int& start, const int& end) {
		for (int i = start;i <= end;i++) {
			processOrder(orderVec[i]);
		}
	};

	int ordersPerThread = (orderVec.size()) / num_threads;

	for (int i = 0;i < num_threads;i++) {
		int start = i * ordersPerThread;
		int end = (i == orderVec.size() - 1) ? orderVec.size() : start + ordersPerThread;

		threads.emplace_back(process_chunk, start, end);
	}


	for (auto& thread : threads) {
		thread.join();
	}

}

void OrderEngine::processOrder(const std::shared_ptr<Order>& order) {
	// Now process the order
	std::mutex mtx;

	mtx.lock();
	if (order->oType == OrderType::MARKET) {
		executeMarketOrder(order);
	}
	else {
		executeLimitOrder(order);
	}
	mtx.unlock();
}

void OrderEngine::executeMarketOrder(const std::shared_ptr<Order>& order) {
	const auto& counterBook = (order->oSide == OrderSide::BUY) ? orderBook.GetBidBook().getTopOfBook() : orderBook.GetAskBook().getTopOfBook();
	//const std::vector<int>& counterBook{};

	if (counterBook.empty()) {
		// if counter book is empty
		//std::cerr(ERROR_CODE);
		std::cout << "Book is empty right now. Cannot proceed the orders " << '\n';
		return;
	}

	int remainingQuantity = order->quantity;

	// now you have to execute this
	for (const auto& level : counterBook) {
		// now we have execute the orders by quantities
		if (remainingQuantity < 0) {
			break;
		}

		const int& executedQuantity = std::min(remainingQuantity, level.second);
		remainingQuantity -= executedQuantity;
	}

	if (remainingQuantity > 0) {
		std::cout << "Market order partially filled. Remaining quantity: "
			<< remainingQuantity << std::endl;
	}
}

void OrderEngine::executeLimitOrder(const std::shared_ptr<Order>& order) {
	const auto& bidBook = orderBook.GetBidBook(); // buy order book
	const auto& askBook = orderBook.GetBidBook(); // sell order book

	if (bidBook.isEmpty() && askBook.isEmpty()) {
		std::cout << "Limit order added in the book." << '\n';
		orderBook.addOrder(order); // add order in the book
		return;
	}

	// Could be a buy order
	if (order->oSide == OrderSide::BUY) {
		// now since this is a limit buy order look for limit sell order and if you find anything execute this order
		if (order->price >= bidBook.getReadyBookPrice()) {
			// now execute this order
			executeMarketOrder(order);
		}
		else {
			std::cout << "Limit order added to the book." << '\n';
			orderBook.addOrder(order);
		}
	}
	else { // Could be a sell order
		if (order->price <= askBook.getReadyBookPrice()) {
			executeMarketOrder(order);
		}
		else {
			std::cout << "Limit order added to the book." << '\n';
			orderBook.addOrder(order);
		}
	}
}

void OrderEngine::printOrderBookStatus() {
	std::cout << "Order Book Status:" << '\n';
	std::cout << "Bids:" << '\n';
	for (const auto& level : orderBook.GetBidBook().getTopOfBook()) {
		std::cout << "  Price: " << level.first << ", Quantity: " << level.second
			<< '\n';
	}
	std::cout << "Asks:" << '\n';
	for (const auto& level : orderBook.GetAskBook().getTopOfBook()) {
		std::cout << "  Price: " << level.first << ", Quantity: " << level.second
			<< '\n';
	}
	std::cout << '\n';
}

