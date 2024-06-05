#include "../includes/catch_amalgamated.hpp"
#include "../src/classes/price.hpp"

TEST_CASE("Price init")
{
    auto price = Price(1000);
    REQUIRE(price.value() == 1000);
}
TEST_CASE("Operators")
{
    SECTION("Add")
    {
        auto price1 = Price(1000);
        auto price2 = Price(1000);
        price1 += price2;
        REQUIRE(price1.value() == 2000);
        REQUIRE((price1 + price2) == Price(3000));
    }
    SECTION("Subtract")
    {
        auto price1 = Price(1500);
        auto price2 = Price(500);
        price1 -= price2;
        REQUIRE(price1.value() == 1000);
        REQUIRE(price1 - price2 == Price(500));
    }
    SECTION("Equals")
    {
        auto price1 = Price(1000);
        auto price2 = Price(1000);
        auto price3 = Price(3000);
        REQUIRE(price1 == price2);
        REQUIRE(price1 != price3);
    }
}
TEST_CASE("Stringify price")
{
    auto price = Price(2005);
    REQUIRE(std::string(price).substr(0, 5) == "20.05");
}