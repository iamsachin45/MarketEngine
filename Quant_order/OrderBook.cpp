#include "OrderBook.hpp"

void OrderBook::addOrder(const std::shared_ptr<Order>& order) {
	// We need to push in sorted order
	if (order->oSide == OrderSide::BUY) {
	
		bidBook.addOrder(order);
	}
	else {
		askBook.addOrder(order);
	}
}

void OrderBook::removeOrder(const std::shared_ptr<Order>& order) {

}

BidBook OrderBook::GetBidBook() {
	return bidBook;
}

AskBook OrderBook::GetAskBook() {
	return askBook;
}



