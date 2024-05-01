#include <iostream>
// #include "supermarket.hpp"
#include "simulation.hpp"
#include "product/hygiene_product.hpp"
int main()
{
    auto simulation = Simulation();
    simulation.run();
    // auto market = Supermarket(3, 2, 3, 2);
    // Client client = Client("Jonh", "Client", 135);
    // client.add_to_cart(std::make_shared<HygieneProduct>(HygieneProduct("Product1", 100)));
    // market.get_least_popular_register()->add_client(std::make_shared<Client>(client));
    // market.get_least_popular_register()->add_client(std::make_shared<Client>(client));
    // market.get_least_popular_register()->add_client(std::make_shared<Client>(client));
    // market.get_least_popular_helpdesk()->add_client(std::make_shared<Client>(client));
    // market.handle_registers();
    // market.handle_helpdesks();
    // market.handle_registers();
    // market.handle_registers();
    // market.handle_registers();
    // market.collect_bills();
    return 0;
}