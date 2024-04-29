#include <iostream>
#include "supermarket.hpp"
int main()
{
    auto market = Supermarket(3, 2);
    market.handle_registers();
    market.handle_registers();
    return 0;
}