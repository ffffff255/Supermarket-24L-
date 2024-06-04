#include "../../includes/catch_amalgamated.hpp"
#include "../../src/classes/human/client.hpp"
#include "../../src/classes/human/cashier.hpp"

TEST_CASE("Cashier init")
{
    REQUIRE_NOTHROW(Cashier("John", "Cashier", std::make_shared<Register<>>()));
    std::shared_ptr<Register<>> reg;
    REQUIRE_THROWS(Cashier("John", "Cashier", reg));
    // auto client = std::make_unique<Client>(Client("John", "Client", 150, true));
    // auto product = Product("Name", 100);
    // client->add_to_cart(std::make_unique<Product>(product));
    // auto cashier = Cashier("Mike", "Cashier", 152);
    // auto scanned_product = cashier.scan_product(client);
    // REQUIRE(scanned_product);
    // REQUIRE(*(scanned_product.value()) == product);
    // scanned_product = cashier.scan_product(client);
    // REQUIRE(!scanned_product);
}
TEST_CASE("Cashier work")
{
    SECTION("Non empty queue")
    {
        auto reg = std::make_shared<Register<>>();
        auto cashier = Cashier("John", "Cashier", reg);
        auto client = std::make_unique<Client<>>("John", "Client");
        client->add_to_cart(std::make_shared<Product>(Section::BakedGoods, "Name", 1000, VAT::A));
        reg->join_queue(std::move(client));
        // Accept client
        do
        {
            cashier.work();
        } while (cashier.current_action()!=CashierAction::ScanProduct);
        REQUIRE(reg->queue_len() == 0);
        // Scan products
        do
        {
            cashier.work();
        } while (cashier.current_action()!=CashierAction::GiveReceipt);
        // Give the bill to the client
        do
        {
            cashier.work();
        } while (cashier.current_action()==CashierAction::GiveReceipt);
        REQUIRE(reg->receipts().size() == 1);
        REQUIRE(reg->receipts()[0]->calculate_brutto_sum() == Price(1230));
    }
    SECTION("Empty queue")
    {
        auto reg = std::make_shared<Register<>>();
        auto cashier = Cashier("John", "Cashier", reg);
        cashier.work();
        REQUIRE(reg->queue_len() == 0);
    }
}
TEST_CASE("Stringify cashier")
{
    auto reg = std::make_shared<Register<>>();
    auto cashier = Cashier("John", "Cashier", reg);
    REQUIRE(std::format("Cashier John Cashier [{}]", cashier.id()) == std::string(cashier));
}