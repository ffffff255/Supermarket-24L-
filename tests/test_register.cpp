#include "../includes/catch_amalgamated.hpp"
#include "../src/classes/register.hpp"

TEST_CASE("Register init")
{
    auto reg = Register();
    REQUIRE(!reg.is_open());
    REQUIRE(reg.receipts().empty());
    reg.open();
    REQUIRE(reg.is_open());
    reg.close();
    REQUIRE(!reg.is_open());
}
TEST_CASE("Register queue")
{

    SECTION("Valid client ptr")
    {
        auto reg = Register();
        auto client = std::make_unique<Client<>>("John", "Client");
        reg.join_queue(std::move(client));
        REQUIRE(reg.queue_len() != 0);
    }
    SECTION("Null client ptr")
    {
        auto reg = Register();
        std::unique_ptr<Client<>> client;
        REQUIRE_THROWS(reg.join_queue(std::move(client)));
    }
}
TEST_CASE("Register bills")
{
    auto reg = Register();
    auto bill = std::make_unique<Receipt>();
    bill->add_product(std::make_shared<Product>(Section::Alcohol, "Name", 100, VAT::A));
    reg.add_receipt(std::move(bill));
    REQUIRE(reg.receipts().size() == 1);
    reg.clear_receipts();
    REQUIRE(reg.receipts().empty());
}