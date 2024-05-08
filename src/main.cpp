#include <iostream>
// #include "supermarket.hpp"
#include "simulation.hpp"
#include "product/hygiene_product.hpp"
int main()
{
    auto simulation = Simulation();
    simulation.run();
    return 0;
}