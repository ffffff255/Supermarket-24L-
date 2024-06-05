#include "../../includes/catch_amalgamated.hpp"
#include "../../src/classes/human/client.hpp"
#include "../../src/classes/human/assistant.hpp"

TEST_CASE("Assistant init")
{
    std::shared_ptr<ClientQueue<>> help_q;
    std::shared_ptr<std::list<std::unique_ptr<Client<>>>> client_l;
    REQUIRE_NOTHROW(Assistant("John", "Cashier", std::make_shared<ClientQueue<>>(), std::make_shared<std::list<std::unique_ptr<Client<>>>>()));
    REQUIRE_THROWS_AS(Assistant("John", "Cashier", help_q, client_l), NullPtrError);
}
TEST_CASE("Assistant work")
{
    SECTION("Non empty queue")
    {
        auto help_q = std::make_shared<ClientQueue<>>();
        auto client_l = std::make_shared<std::list<std::unique_ptr<Client<>>>>();
        auto assistant = Assistant("John", "Cashier", help_q, client_l);
        auto client = std::make_unique<Client<>>("John", "Client");
        auto product_a = std::make_shared<Product>(Section::Alcohol, "Name", 100, VAT::A);
        client->pick_desired_product(product_a);
        help_q->push(std::move(client));
        // Get the action time to 0
        do
        {
            assistant.work();
        } while (!assistant.action_completed());
        // Actually answer the question
        assistant.work();
        REQUIRE(help_q->empty());
        // Client got moved to the other list after their question was answered
        REQUIRE(client_l->size() == 1);
    }
    SECTION("Empty queue")
    {
        auto help_q = std::make_shared<ClientQueue<>>();
        auto client_l = std::make_shared<std::list<std::unique_ptr<Client<>>>>();
        auto assistant = Assistant("John", "Cashier", help_q, client_l);
        REQUIRE_NOTHROW(assistant.work());
    }
}
TEST_CASE("Stringify assistant")
{
    auto help_q = std::make_shared<ClientQueue<>>();
    auto client_l = std::make_shared<std::list<std::unique_ptr<Client<>>>>();
    auto assistant = Assistant("John", "Cashier", help_q, client_l);
    REQUIRE(std::format("Assistant John Cashier [{}]", assistant.id()) == std::string(assistant));
}