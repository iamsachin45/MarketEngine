#include "BidBook.hpp"

void BidBook::addOrder(const std::shared_ptr<Order>& order) {
	
	const auto& it = std::lower_bound(prices.begin(), prices.end(), order->price,
		std::greater<>());
	const size_t& index = std::distance(prices.begin(), it);
	if (it != prices.end() && *it == order->price) {
		quantities[index] += order->quantity;
	}
	else {
		prices.insert(it, order->price);
		quantities.insert(quantities.begin() + index, order->quantity);
	}
}

void BidBook::removeOrder(double price, int quantities) {

}

std::vector<std::pair<double, int>> BidBook::getTopOfBook(int level) {
	std::vector<std::pair<double, int>> topOfBook;

	for (int i = 0;i < prices.size() && i<level;i++) {
		topOfBook.emplace_back(prices[i], quantities[i]);
	}
	return topOfBook;
}


bool BidBook::isEmpty() const {
	return prices.empty();
}

double BidBook::getReadyBookPrice() const {
	return prices[0];
}