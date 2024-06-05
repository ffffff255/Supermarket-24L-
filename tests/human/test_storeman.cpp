#include "../../includes/catch_amalgamated.hpp"
#include "../../src/classes/human/storeman.hpp"
#include "../../src/classes/errors.hpp"

TEST_CASE("Storeman init")
{
    SECTION("valid")
    {
        std::shared_ptr<ProductStock> products = std::make_shared<ProductStock>();
        products->push_back(ProductEntry(std::make_shared<Product>(Section::Alcohol, "Name", 100, VAT::A), 2));
        auto sm = Storeman("John", "Storeman", products);
        REQUIRE(sm.name() == "John");
        REQUIRE(sm.surname() == "Storeman");
    }
    SECTION("Invalid")
    {
        REQUIRE_THROWS_AS(Storeman("John", "Storeman", nullptr), NullPtrError);
    }
}
TEST_CASE("Storeman work")
{
    std::shared_ptr<ProductStock> products = std::make_shared<ProductStock>();
    products->push_back(ProductEntry(std::make_shared<Product>(Section::Alcohol, "Name", 100, VAT::A), 2));
    auto sm = Storeman("John", "Storeman", products);
    do
    {
        sm.work();
    } while (!sm.action_completed());
    sm.work();
    REQUIRE(products->at(0).second == 2 + RESTOCK_AMOUNT);
}
TEST_CASE("Stringify storeman")
{
    std::shared_ptr<ProductStock> products = std::make_shared<ProductStock>();
    products->push_back(ProductEntry(std::make_shared<Product>(Section::Alcohol, "Name", 100, VAT::A), 2));
    auto sm = Storeman("John", "Storeman", products);
    REQUIRE(std::string(sm) == std::format("Storeman John Storeman [{}]", sm.id()));
}