#ifndef ORDER_BOOK
#define ORDER_BOOK

#include "BidBook.hpp"
#include "AskBook.hpp"

class OrderBook {
public:
	BidBook bidBook;
	AskBook askBook;

	void addOrder(const std::shared_ptr<Order>& order);
	void removeOrder(const std::shared_ptr<Order>& order);

	BidBook GetBidBook();
	AskBook GetAskBook();
};

#endif