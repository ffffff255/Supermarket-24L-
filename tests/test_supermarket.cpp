#include "../includes/catch_amalgamated.hpp"
#include "../src/classes/supermarket.hpp"
#include "../src/classes/human/cashier.hpp"
#include "../src/classes/human/assistant.hpp"
#include "../src/classes/human/storeman.hpp"
#include <functional>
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
TEST_CASE("Random product")
{
    auto ps = std::make_shared<ProductStock>();
    auto p1 = std::make_shared<Product>(Section::Alcohol, "Name", 100, VAT::A);
    auto p2 = std::make_shared<Product>(Section::BakedGoods, "Name2", 120, VAT::B);
    ps->push_back(std::make_pair(p1, 5));
    ps->push_back(std::make_pair(p2, 5));
    auto supermarket = Supermarket(2, ps, std::make_shared<Output>("s.txt"));
    auto engine = std::minstd_rand(0);
    REQUIRE(*supermarket.random_product(engine) == *p2);
}
int get_num()
{
    return 0;
}
int get_num2()
{
    return 2;
}
TEST_CASE("Client actions")
{
<<<<<<< HEAD
    SECTION("Check price")
    {
        auto ps = std::make_shared<ProductStock>();
        auto p1 = std::make_shared<Product>(Section::Alcohol, "Name", 100, VAT::A);
        auto p2 = std::make_shared<Product>(Section::BakedGoods, "Name2", 120, VAT::B);
        ps->push_back(std::make_pair(p1, 5));
        ps->push_back(std::make_pair(p2, 5));
        auto supermarket = Supermarket<int()>(1, ps, std::make_shared<Output>("s.txt"));

        supermarket.add_client(std::make_unique<Client<>>("John", "Client", 1));
        supermarket.add_employee(std::make_unique<Cashier<>>("John", "Cashier", supermarket.registers()[0]));
        auto client = supermarket.roaming_clients()->begin();
        do
        {
            supermarket.client_actions(get_num);
        } while (!(*supermarket.roaming_clients()->begin())->action_completed());
        REQUIRE((*client)->current_action() == ClientAction::PickProduct);
        REQUIRE(*(*client)->desired_product() == *p1);
        do
        {
            supermarket.client_actions(get_num2);
        } while (!(*supermarket.roaming_clients()->begin())->action_completed());
        REQUIRE((*client)->current_action() == ClientAction::GoToLocation);
        do
        {
            supermarket.client_actions(get_num);
        } while (!(*supermarket.roaming_clients()->begin())->action_completed());
        REQUIRE((*client)->current_action() == ClientAction::CheckPrice);
        do
        {
            supermarket.client_actions(get_num);
        } while (supermarket.roaming_clients()->size() > 0 && !(*supermarket.roaming_clients()->begin())->action_completed());
        REQUIRE((*client)->current_action() == ClientAction::AddToCart);
        do
        {
            supermarket.client_actions(get_num);
        } while (supermarket.roaming_clients()->size() > 0 && !(*supermarket.roaming_clients()->begin())->action_completed());
        REQUIRE(supermarket.registers()[0]->queue().size() == 1);
    }
    SECTION("Ask question")
    {
        auto ps = std::make_shared<ProductStock>();
        auto p1 = std::make_shared<Product>(Section::Alcohol, "Name", 100, VAT::A);
        auto p2 = std::make_shared<Product>(Section::BakedGoods, "Name2", 120, VAT::B);
        ps->push_back(std::make_pair(p1, 5));
        ps->push_back(std::make_pair(p2, 5));
        auto supermarket = Supermarket<int()>(1, ps, std::make_shared<Output>("s.txt"));
        supermarket.add_client(std::make_unique<Client<>>("John", "Client", 1));
        auto client = supermarket.roaming_clients()->begin();
        do
        {
            supermarket.client_actions(get_num);
        } while (supermarket.roaming_clients()->size() > 0 && !(*supermarket.roaming_clients()->begin())->action_completed());
        REQUIRE((*client)->current_action() == ClientAction::PickProduct);
        do
        {
            supermarket.client_actions(get_num);
        } while (supermarket.roaming_clients()->size() > 0 && !(*supermarket.roaming_clients()->begin())->action_completed());
        REQUIRE(supermarket.help_queue()->size() == 1);
    }
=======
    auto ps = std::make_shared<ProductStock>();
    auto p1 = std::make_shared<Product>(Section::Alcohol, "Name", 100, VAT::A);
    auto p2 = std::make_shared<Product>(Section::BakedGoods, "Name2", 120, VAT::B);
    ps->push_back(std::make_pair(p1, 5));
    ps->push_back(std::make_pair(p2, 5));
    auto supermarket = Supermarket(2, ps, std::make_shared<Output>("s.txt"));
    supermarket.add_client(std::make_unique<Client<>>("John", "Client", 1));
    auto engine = std::minstd_rand(0);
    supermarket.client_actions(engine);
    auto client = supermarket.roaming_clients()->begin();
    REQUIRE((*client)->current_action() == ClientAction::PickProduct);
    REQUIRE(*(*client)->desired_product() == *p1);
    engine.seed(0);
    supermarket.client_actions(engine);
    engine.seed(0);
    supermarket.client_actions(engine);
    engine.seed(0);
    supermarket.client_actions(engine);
    REQUIRE((*client)->current_action() == ClientAction::GoToLocation);
    engine.seed(0);
    supermarket.client_actions(engine);
    REQUIRE((*client)->current_action() == ClientAction::CheckPrice);
    engine.seed(0);
    supermarket.client_actions(engine);
    REQUIRE((*client)->current_action() == ClientAction::AddToCart);
>>>>>>> 8ea2f95a90f8dbe6f1210f5f089491968dfa308d
}
TEST_CASE("Employee actions")
{
    auto ps = std::make_shared<ProductStock>();
    auto p1 = std::make_shared<Product>(Section::Alcohol, "Name", 100, VAT::A);
    auto p2 = std::make_shared<Product>(Section::BakedGoods, "Name2", 120, VAT::B);
    ps->push_back(std::make_pair(p1, 5));
    // ps->push_back(std::make_pair(p2, 5));
    auto supermarket = Supermarket(2, ps, std::make_shared<Output>("s.txt"));
    supermarket.add_client(std::make_unique<Client<>>("John", "Client"));
    supermarket.add_employee(std::make_unique<Cashier<>>("John", "Cashier", supermarket.registers()[0]));
    supermarket.add_employee(std::make_unique<Assistant<>>("John", "Assistant", supermarket.help_queue(), supermarket.roaming_clients()));
    supermarket.add_employee(std::make_unique<Storeman>("John", "Storeman", supermarket.product_stock()));
    (*supermarket.roaming_clients()->begin())->set_action(ClientAction::AskQuestion);
}
TEST_CASE("Collect receipts")
{
    auto ps = std::make_shared<ProductStock>();
    auto p1 = std::make_shared<Product>(Section::Alcohol, "Name", 100, VAT::A);
    auto p2 = std::make_shared<Product>(Section::BakedGoods, "Name2", 120, VAT::B);
    ps->push_back(std::make_pair(p1, 5));
    ps->push_back(std::make_pair(p2, 5));
    auto supermarket = Supermarket(2, ps, std::make_shared<Output>("s.txt"));
    auto receipt1 = std::make_unique<Receipt>();
    auto receipt2 = std::make_unique<Receipt>();
    receipt1->add_product(p1);
    receipt1->add_product(p2);
    receipt2->add_product(p1);
    supermarket.registers()[0]->add_receipt(std::move(receipt1));
    supermarket.registers()[1]->add_receipt(std::move(receipt2));
    auto sum = supermarket.collect_receipts();
    REQUIRE(sum == Price(375));
}