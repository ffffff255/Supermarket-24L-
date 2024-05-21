#include "../../includes/catch_amalgamated.hpp"
#include "../../src/human/client.hpp"
TEST_CASE("Init")
{
    SECTION("Valid init no invoice")
    {
        auto client = Client("John", "Client", 150);
        REQUIRE(client.get_first_name() == "John");
        REQUIRE(client.get_last_name() == "Client");
        REQUIRE(client.get_id() == 150);
        REQUIRE(client.get_location() == Location::Unspecified);
        REQUIRE(!client.get_wants_invoice());
    }
    SECTION("Valid init with invoice")
    {
        auto client = Client("John", "Client", 150, true);
        REQUIRE(client.get_first_name() == "John");
        REQUIRE(client.get_last_name() == "Client");
        REQUIRE(client.get_id() == 150);
        REQUIRE(client.get_location() == Location::Unspecified);
        REQUIRE(client.get_wants_invoice());
    }
    SECTION("Invalid init")
    {
        REQUIRE_THROWS_AS(Client("John", "", 1), std::invalid_argument);
        REQUIRE_THROWS_AS(Client("John", "", 1, true), std::invalid_argument);
        REQUIRE_THROWS_AS(Client("", "Man", 1), std::invalid_argument);
        REQUIRE_THROWS_AS(Client("", "Man", 1, true), std::invalid_argument);
    }
}
TEST_CASE("Cart methods")
{
    SECTION("Add to cart")
    {
        auto client = Client("John", "Client", 150, true);
        auto product = Product("Name", 100);
        client.add_to_cart(std::make_unique<Product>(product));
        REQUIRE(product == *client.get_cart()[0]);
    }
    SECTION("Remove from cart")
    {
        auto client = Client("John", "Client", 150, true);
        auto product = Product("Name", 100);
        auto product2 = Product("Name2", 100);
        client.add_to_cart(std::make_unique<Product>(product));
        client.add_to_cart(std::make_unique<Product>(product2));
        REQUIRE(product2 == *(client.remove_from_cart()));
        REQUIRE(product == *(client.remove_from_cart()));
        REQUIRE(client.cart_empty());
    }
}