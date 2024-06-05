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
        REQUIRE_THROWS_AS(Client("John", "", 1), EmptyNameError);
        REQUIRE_THROWS_AS(Client("John", "", 1, true), EmptyNameError);
        REQUIRE_THROWS_AS(Client("", "Man", 1), EmptyNameError);
        REQUIRE_THROWS_AS(Client("", "Man", 1, true), EmptyNameError);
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
        REQUIRE_THROWS_AS(client.pop_cart(),EmptyCartError);
    }
}
void finish_client_action(Client<> &client, int num, bool run_last = true)
{
    while (!client.action_completed())
    {
        client.pick_action(num);
    }
    if (run_last)
        client.pick_action(num);
}
TEST_CASE("Client pick_action")
{
    SECTION("Random events happening")
    {
        auto client = Client("John", "Client", 2, true);

        client.pick_desired_product(std::make_shared<Product>(Section::Alcohol, "Name", 10, VAT::A));
        REQUIRE(client.current_action() == ClientAction::Enter);
        finish_client_action(client, 0);
        REQUIRE(client.current_action() == ClientAction::PickProduct);
        client.set_action(ClientAction::PickProduct);
        finish_client_action(client, 0);
        REQUIRE(client.current_action() == ClientAction::AskQuestion);
        client.set_action(ClientAction::PickProduct);
        finish_client_action(client, 4);

        REQUIRE(client.current_action() == ClientAction::GoToLocation);
        finish_client_action(client, 0);

        REQUIRE(client.current_action() == ClientAction::CheckPrice);
    }
    SECTION("Random events not happening")
    {
        auto client = Client("John", "Client", 2, true);
        client.pick_desired_product(std::make_shared<Product>(Section::Alcohol, "Name", 10, VAT::A));
        REQUIRE(client.current_action() == ClientAction::Enter);
        finish_client_action(client, 3);
        REQUIRE(client.current_action() == ClientAction::PickProduct);
        client.set_action(ClientAction::PickProduct);
        finish_client_action(client, 3);
        REQUIRE(client.current_action() == ClientAction::GoToLocation);
        client.go_to(Section::Alcohol);
        client.set_action(ClientAction::PickProduct);
        finish_client_action(client, 3);

        REQUIRE(client.current_action() == ClientAction::AddToCart);
        client.add_to_cart(std::make_shared<Product>(Section::Alcohol, "Name", 10, VAT::A));
        finish_client_action(client, 3);

        REQUIRE(client.current_action() == ClientAction::PickProduct);
        finish_client_action(client, 3);

        REQUIRE(client.current_action() == ClientAction::AddToCart);
        client.add_to_cart(std::make_shared<Product>(Section::Alcohol, "Name", 10, VAT::A));

        finish_client_action(client, 4);
        REQUIRE(client.current_action() == ClientAction::Leave);
    }
}
TEST_CASE("Client to string")
{
    auto client = Client("John", "Client", 2, true);
    REQUIRE(std::string(client) == std::format("Client John Client [{}]", client.id()));
}