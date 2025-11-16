#ifndef ASK_BOOK_HPP
#define ASK_BOOK_HPP

#include <vector>
#include <algorithm>
#include "Order.hpp"
#include <memory>

class AskBook {
public:
	std::vector<double> prices;
	std::vector<int> quantities;

	void addOrder(const std::shared_ptr<Order>& order);
	void removeOrder(double price, int quantity);
	std::vector<std::pair<double, int>> getTopOfBook(int level = 5);

	bool isEmpty() const;
	double getReadyBookPrice() const;
};

#endif // !ASK_BOOK_HPP
