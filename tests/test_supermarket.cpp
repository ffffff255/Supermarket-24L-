#include "../includes/catch_amalgamated.hpp"
#include "../src/classes/supermarket.hpp"
#include "../src/classes/human/cashier.hpp"
#include "../src/classes/human/assistant.hpp"
#include "../src/classes/human/storeman.hpp"
TEST_CASE("Supermarket init")
{
    SECTION("Valid")
    {
        auto ps = std::make_shared<ProductStock>();
        ps->push_back(std::make_pair(std::make_shared<Product>(Section::Alcohol, "Name", 100, VAT::A), 5));
        REQUIRE_NOTHROW(Supermarket(2, ps, nullptr));
        REQUIRE_NOTHROW(Supermarket(2, ps, std::make_shared<Output>("s.txt")));
        auto supermarket = Supermarket(2, ps, std::make_shared<Output>("s.txt"));
        REQUIRE(supermarket.roaming_clients()->empty());
        REQUIRE(supermarket.help_queue()->empty());
    }
    SECTION("Invalid")
    {
        auto ps = std::make_shared<ProductStock>();
        REQUIRE_THROWS_AS(Supermarket(2, ps, nullptr), EmptyProductStockError);
        ps->push_back(std::make_pair(nullptr, 5));
        REQUIRE_THROWS_AS(Supermarket(2, ps, nullptr), NullPtrError);
    }
}
TEST_CASE("Add humans")
{
    SECTION("Add employee")
    {
        auto ps = std::make_shared<ProductStock>();
        ps->push_back(std::make_pair(std::make_shared<Product>(Section::Alcohol, "Name", 100, VAT::A), 5));
        auto supermarket = Supermarket(2, ps, std::make_shared<Output>("s.txt"));
        supermarket.add_employee(std::make_unique<Cashier<>>("John", "Cashier", supermarket.registers()[0]));
        supermarket.add_employee(std::make_unique<Assistant<>>("John", "Assistant", supermarket.help_queue(), supermarket.roaming_clients()));
        supermarket.add_employee(std::make_unique<Storeman>("John", "Storeman", supermarket.product_stock()));
        REQUIRE(supermarket.total_employees() == 3);
    }
    SECTION("Add clients")
    {
        auto ps = std::make_shared<ProductStock>();
        ps->push_back(std::make_pair(std::make_shared<Product>(Section::Alcohol, "Name", 100, VAT::A), 5));
        auto supermarket = Supermarket(2, ps, std::make_shared<Output>("s.txt"));
        supermarket.add_client(std::make_unique<Client<>>("John", "Client"));
        supermarket.add_client(std::make_unique<Client<>>("John", "Client"));
        supermarket.add_client(std::make_unique<Client<>>("John", "Client"));
        REQUIRE(supermarket.total_clients() == 3);
    }
}