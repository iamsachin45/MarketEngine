#ifndef BID_BOOK_HPP
#define BID_BOOK_HPP

#include <vector>
#include <memory>
#include "Order.hpp"

class BidBook {
public:
	std::vector<double> prices;
	std::vector<int> quantities;

	void addOrder(const std::shared_ptr<Order>& order);
	void removeOrder(double price, int quantities);
	std::vector<std::pair<double, int>> getTopOfBook(int level = 5);

	bool isEmpty() const;
	double getReadyBookPrice() const;
};


#endif