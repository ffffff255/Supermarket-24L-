#include "../includes/catch_amalgamated.hpp"
#include "../src/product/product.hpp"
#include "../src/product/hygiene_product.hpp"
#include "../src/product/food_product.hpp"
#include "../src/product/snack_product.hpp"
#include "../src/product/drink_product.hpp"
TEST_CASE("Base product")
{
    SECTION("Valid init")
    {
        auto product = Product("Name", 100);
        REQUIRE(product.get_name() == "Name");
        REQUIRE(product.get_netto_price() == 100);
        REQUIRE(product.get_vat_ammount() == 0);
        REQUIRE(product.get_brutto_price() == 100);
        REQUIRE(product.get_location() == Location::Unspecified);
    }
    SECTION("Zero price")
    {
        auto product = Product("Name", 0);
        REQUIRE(product.get_name() == "Name");
        REQUIRE(product.get_netto_price() == 0);
        REQUIRE(product.get_vat_ammount() == 0);
        REQUIRE(product.get_brutto_price() == 0);
        REQUIRE(product.get_location() == Location::Unspecified);
        REQUIRE_NOTHROW(product.set_price(0));
    }
    SECTION("Invalid init")
    {
        REQUIRE_THROWS_AS(Product("", 100), std::invalid_argument);
    }
    SECTION("Setters")
    {
        auto product = Product("Name", 100);
        REQUIRE_THROWS_AS(product.set_name(""), std::invalid_argument);
        product.set_name("New");
        REQUIRE(product.get_name() == "New");
        product.set_price(120);
        REQUIRE(product.get_netto_price() == 120);
        REQUIRE(product.get_vat_ammount() == 0);
        REQUIRE(product.get_brutto_price() == 120);
    }
}
TEST_CASE("Operator==")
{
    SECTION("Product comparison")
    {
        auto product = Product("Name", 100);
        auto product2 = Product("Name", 100);
        auto product3 = Product("Name1", 100);
        auto product4 = Product("Name", 150);
        REQUIRE(product2 == product);
        REQUIRE(product != product3);
        REQUIRE(product != product4);
    }
    SECTION("Different type")
    {
        auto product = Product("Name", 100);
        auto product2 = HygieneProduct("Name", 100);
        REQUIRE(product != product2);
    }
}
TEST_CASE("Hygiene product")
{
    SECTION("Valid init")
    {
        auto product = HygieneProduct("Name", 100);
        REQUIRE(product.get_name() == "Name");
        REQUIRE(product.get_netto_price() == 100);
        REQUIRE(product.get_vat_ammount() == 23);
        REQUIRE(product.get_brutto_price() == 123);
        REQUIRE(product.get_location() == Location::Hygiene);
    }
    SECTION("Zero price")
    {
        auto product = HygieneProduct("Name", 0);
        REQUIRE(product.get_name() == "Name");
        REQUIRE(product.get_netto_price() == 0);
        REQUIRE(product.get_vat_ammount() == 0);
        REQUIRE(product.get_brutto_price() == 0);
        REQUIRE(product.get_location() == Location::Hygiene);
        REQUIRE_NOTHROW(product.set_price(0));
    }
    SECTION("Invalid init")
    {
        REQUIRE_THROWS_AS(HygieneProduct("", 100), std::invalid_argument);
    }
    SECTION("Setters")
    {
        auto product = HygieneProduct("Name", 100);
        REQUIRE_THROWS_AS(product.set_name(""), std::invalid_argument);
        product.set_name("New");
        REQUIRE(product.get_name() == "New");
        product.set_price(120);
        REQUIRE(product.get_netto_price() == 120);
        REQUIRE(product.get_vat_ammount() == 27);
        REQUIRE(product.get_brutto_price() == (120 * 123) / 100);
    }
}
TEST_CASE("Food product")
{
    SECTION("Valid init")
    {
        auto product = FoodProduct("Name", 100);
        REQUIRE(product.get_name() == "Name");
        REQUIRE(product.get_netto_price() == 100);
        REQUIRE(product.get_vat_ammount() == 0);
        REQUIRE(product.get_brutto_price() == 100);
        REQUIRE(product.get_location() == Location::Food);
    }
    SECTION("Zero price")
    {
        auto product = FoodProduct("Name", 0);
        REQUIRE(product.get_name() == "Name");
        REQUIRE(product.get_netto_price() == 0);
        REQUIRE(product.get_vat_ammount() == 0);
        REQUIRE(product.get_brutto_price() == 0);
        REQUIRE(product.get_location() == Location::Food);
        REQUIRE_NOTHROW(product.set_price(0));
    }
    SECTION("Invalid init")
    {
        REQUIRE_THROWS_AS(FoodProduct("", 100), std::invalid_argument);
    }
    SECTION("Setters")
    {
        auto product = FoodProduct("Name", 100);
        REQUIRE_THROWS_AS(product.set_name(""), std::invalid_argument);
        product.set_name("New");
        REQUIRE(product.get_name() == "New");
        product.set_price(120);
        REQUIRE(product.get_netto_price() == 120);
        REQUIRE(product.get_vat_ammount() == 0);
        REQUIRE(product.get_brutto_price() == 120);
    }
}
TEST_CASE("Snack product")
{
    SECTION("Valid init")
    {
        auto product = SnackProduct("Name", 100);
        REQUIRE(product.get_name() == "Name");
        REQUIRE(product.get_netto_price() == 100);
        REQUIRE(product.get_brutto_price() == 123);
        REQUIRE(product.get_vat_ammount() == 23);
        REQUIRE(product.get_location() == Location::Snacks);
    }
    SECTION("Zero price")
    {
        auto product = SnackProduct("Name", 0);
        REQUIRE(product.get_name() == "Name");
        REQUIRE(product.get_netto_price() == 0);
        REQUIRE(product.get_vat_ammount() == 0);
        REQUIRE(product.get_brutto_price() == 0);
        REQUIRE(product.get_location() == Location::Snacks);
        REQUIRE_NOTHROW(product.set_price(0));
    }
    SECTION("Invalid init")
    {
        REQUIRE_THROWS_AS(SnackProduct("", 100), std::invalid_argument);
    }
    SECTION("Setters")
    {
        auto product = SnackProduct("Name", 100);
        REQUIRE_THROWS_AS(product.set_name(""), std::invalid_argument);
        product.set_name("New");
        REQUIRE(product.get_name() == "New");
        product.set_price(120);
        REQUIRE(product.get_netto_price() == 120);
        REQUIRE(product.get_vat_ammount() == 27);
        REQUIRE(product.get_brutto_price() == 147);
    }
}
TEST_CASE("Drink product")
{
    SECTION("Valid init")
    {
        auto product = DrinkProduct("Name", 100);
        REQUIRE(product.get_name() == "Name");
        REQUIRE(product.get_netto_price() == 100);
        REQUIRE(product.get_brutto_price() == 108);
        REQUIRE(product.get_vat_ammount() == 8);
        REQUIRE(product.get_location() == Location::Drinks);
    }
    SECTION("Zero price")
    {
        auto product = DrinkProduct("Name", 0);
        REQUIRE(product.get_name() == "Name");
        REQUIRE(product.get_netto_price() == 0);
        REQUIRE(product.get_vat_ammount() == 0);
        REQUIRE(product.get_brutto_price() == 0);
        REQUIRE(product.get_location() == Location::Drinks);
        REQUIRE_NOTHROW(product.set_price(0));
    }
    SECTION("Invalid init")
    {
        REQUIRE_THROWS_AS(DrinkProduct("", 100), std::invalid_argument);
    }
    SECTION("Setters")
    {
        auto product = DrinkProduct("Name", 100);
        REQUIRE_THROWS_AS(product.set_name(""), std::invalid_argument);
        product.set_name("New");
        REQUIRE(product.get_name() == "New");
        product.set_price(120);
        REQUIRE(product.get_netto_price() == 120);
        REQUIRE(product.get_brutto_price() == 129);
        REQUIRE(product.get_vat_ammount() == 9);
    }
}