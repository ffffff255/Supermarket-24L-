#include "../../includes/catch_amalgamated.hpp"
#include "../../src/classes/human/client.hpp"
TEST_CASE("Client init")
{
    SECTION("Valid init no invoice")
    {
        auto client = Client("John", "Client");
        REQUIRE(client.name() == "John");
        REQUIRE(client.surname() == "Client");
        // REQUIRE(client.id() == 0);
        REQUIRE(client.shopping_list_length() == 0);
        REQUIRE(client.current_location() == Section::Entrance);
        REQUIRE(!client.wants_invoice());
    }
    SECTION("Valid init with invoice")
    {
        auto client = Client("John", "Client", 150, true);
        REQUIRE(client.name() == "John");
        REQUIRE(client.surname() == "Client");
        // REQUIRE(client.id() == 0);
        REQUIRE(client.shopping_list_length() == 150);
        REQUIRE(client.current_location() == Section::Entrance);
        REQUIRE(client.wants_invoice());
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
        auto product = Product(Section::Alcohol, "Name", 10, VAT::A);
        client.add_to_cart(std::make_unique<Product>(product));
        REQUIRE(product == *client.cart().top());
    }
    SECTION("Remove from cart")
    {
        auto client = Client("John", "Client", 2, true);
        auto product = Product(Section::Alcohol, "Name", 10, VAT::A);
        auto product2 = Product(Section::Alcohol, "Name2", 10, VAT::A);
        client.add_to_cart(std::make_unique<Product>(product));
        client.add_to_cart(std::make_unique<Product>(product2));
        REQUIRE(product2 == *(client.pop_cart()));
        REQUIRE(product == *(client.pop_cart()));
        REQUIRE(client.cart_empty());
    }
}
TEST_CASE("Client pick_action")
{
    SECTION("Random events happening")
    {
        auto client = Client("John", "Client", 2, true);

        client.pick_desired_product(std::make_shared<Product>(Section::Alcohol, "Name", 10, VAT::A));
        REQUIRE(client.current_action() == ClientAction::Enter);
        client.pick_action(0);
        REQUIRE(client.current_action() == ClientAction::PickProduct);
        client.set_action(ClientAction::PickProduct);
        client.pick_action(0);
        client.pick_action(0);
        REQUIRE(client.current_action() == ClientAction::AskQuestion);
        client.set_action(ClientAction::PickProduct);
        client.pick_action(4);
        client.pick_action(4);
        REQUIRE(client.current_action() == ClientAction::GoToLocation);
        client.pick_action(0);
        client.pick_action(0);
        client.pick_action(0);
        REQUIRE(client.current_action() == ClientAction::CheckPrice);
    }
    SECTION("Random events not happening")
    {
        auto client = Client("John", "Client", 2, true);
        client.pick_desired_product(std::make_shared<Product>(Section::Alcohol, "Name", 10, VAT::A));
        REQUIRE(client.current_action() == ClientAction::Enter);
        client.pick_action(3);
        REQUIRE(client.current_action() == ClientAction::PickProduct);
        client.set_action(ClientAction::PickProduct);
        client.pick_action(3);
        client.pick_action(3);
        REQUIRE(client.current_action() == ClientAction::GoToLocation);
        client.set_action(ClientAction::PickProduct);
        client.pick_action(3);
        client.pick_action(3);
        REQUIRE(client.current_action() == ClientAction::GoToLocation);
        client.pick_action(3);
        client.pick_action(3);
        client.pick_action(3);
        REQUIRE(client.current_action() == ClientAction::AddToCart);
        client.add_to_cart(std::make_shared<Product>(Section::Alcohol, "Name", 10, VAT::A));
        client.pick_action(3);
        REQUIRE(client.current_action() == ClientAction::PickProduct);
        client.pick_action(3);
        client.pick_action(3);
        client.pick_action(3);
        client.pick_action(3);
        REQUIRE(client.current_action() == ClientAction::AddToCart);
        client.add_to_cart(std::make_shared<Product>(Section::Alcohol, "Name", 10, VAT::A));
        client.pick_action(4);
        REQUIRE(client.current_action() == ClientAction::Leave);
    }
}
TEST_CASE("Client to string")
{
    auto client = Client("John", "Client", 2, true);
    REQUIRE(std::string(client) == std::format("Client John Client [{}]", client.id()));
}