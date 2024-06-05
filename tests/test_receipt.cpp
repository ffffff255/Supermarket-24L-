#include "../includes/catch_amalgamated.hpp"
#include "../src/classes/receipt/invoice.hpp"

TEST_CASE("Bill init")
{
    REQUIRE_NOTHROW(Receipt());
}
TEST_CASE("Invoice init")
{
    REQUIRE_NOTHROW(Invoice(2));
    auto invoice = Invoice(2);
    REQUIRE(invoice.client_id() == 2);
}
TEST_CASE("Bill add product")
{
    auto bill = Receipt();
    bill.add_product(std::make_shared<Product>(Section::Alcohol, "Name", 100, VAT::A));
    bill.add_product(std::make_shared<Product>(Section::Alcohol, "Name2", 100, VAT::B));
    REQUIRE(bill.calculate_brutto_sum() == 231);
    REQUIRE(bill.calculate_netto_sum() == 200);
    REQUIRE(bill.calculate_vat_sum() == 31);
}