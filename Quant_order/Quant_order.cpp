// Quant_order.cpp : This file contains the 'main' function. Program execution begins and ends there.
//

#include <iostream>
#include "OrderEngine.hpp"
#include <chrono>

int main()
{
    std::unique_ptr<OrderEngine> orderEng = std::make_unique<OrderEngine>();
    const auto& start_time = std::chrono::high_resolution_clock::now();
    orderEng->simulateTrading();
    const auto& end_time = std::chrono::high_resolution_clock::now();

    std::cout << "Simulation took "
        << std::chrono::duration_cast<std::chrono::milliseconds>(end_time -
            start_time)
        .count()
        << " ms" << '\n';

    return 0;
}
