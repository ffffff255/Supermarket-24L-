#include "../includes/catch_amalgamated.hpp"
#include "../src/classes/product.hpp"
TEST_CASE("Base product")
{
    SECTION("Valid init")
    {
        auto product = Product(Section::Alcohol, "Name", 100, VAT::A);
        REQUIRE(product.name() == "Name");
        REQUIRE(product.netto_price() == Price(100));
        REQUIRE(product.total_tax() == Price(23));
        REQUIRE(product.brutto_price() == Price(123));
        REQUIRE(product.section() == Section::Alcohol);
    }
    SECTION("Tax categories")
    {
        auto product_a = Product(Section::Alcohol, "Name", 100, VAT::A);
        auto product_b = Product(Section::Alcohol, "Name", 100, VAT::B);
        auto product_c = Product(Section::Alcohol, "Name", 100, VAT::C);
        auto product_d = Product(Section::Alcohol, "Name", 100, VAT::D);
        REQUIRE(product_a.brutto_price() == Price(123));
        REQUIRE(product_b.brutto_price() == Price(108));
        REQUIRE(product_c.brutto_price() == Price(105));
        REQUIRE(product_d.brutto_price() == Price(100));
    }
    SECTION("Zero price")
    {
        auto product = Product(Section::Alcohol, "Name", 0, VAT::A);
        REQUIRE(product.name() == "Name");
        REQUIRE(product.netto_price() == Price(0));
        REQUIRE(product.total_tax() == Price(0));
        REQUIRE(product.brutto_price() == Price(0));
        REQUIRE(product.section() == Section::Alcohol);
    }
    SECTION("Invalid init")
    {
        REQUIRE_THROWS_AS(Product(Section::Alcohol, "", 0, VAT::A), std::invalid_argument);
    }
    SECTION("Setters")
    {
        auto product = Product(Section::Alcohol, "Name", 0, VAT::A);
        REQUIRE_THROWS_AS(product.set_name(""), std::invalid_argument);
        product.set_name("New");
        REQUIRE(product.name() == "New");
        product.set_price(120);
        REQUIRE(product.netto_price() == Price(120));
        REQUIRE(product.total_tax() == Price(27));
        REQUIRE(product.brutto_price() == Price(147));
    }
}
TEST_CASE("Operator==")
{
    SECTION("Product comparison")
    {
        auto product = Product(Section::Alcohol, "Name", 0, VAT::A);
        auto product2 = Product(Section::Alcohol, "Name", 0, VAT::A);
        auto product3 = Product(Section::Alcohol, "Name", 0, VAT::B);
        auto product4 = Product(Section::BakedGoods, "Name", 0, VAT::A);
        auto product5 = Product(Section::Alcohol, "Name2", 0, VAT::A);
        REQUIRE(product2 == product);
        REQUIRE(product != product3);
        REQUIRE(product != product4);
        REQUIRE(product != product5);
    }
}
