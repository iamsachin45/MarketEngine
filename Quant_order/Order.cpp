#include "Order.hpp"

Order::Order(OrderType oT, OrderSide oS, uint64_t quantity, double price) {
	this->oType = oT;
	this->oSide = oS;

	this->quantity = quantity;
	this->price = price;

	this->id = ::id++;
}