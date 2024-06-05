#include "../includes/catch_amalgamated.hpp"
#include "../src/classes/simulation.hpp"

TEST_CASE("Simulation init")
{
    SECTION("Default valid")
    {
        REQUIRE_NOTHROW(Simulation());
    }
    SECTION("Parametrized valid")
    {
        auto engine = std::minstd_rand();
        std::shared_ptr<ProductStock> products = std::make_shared<ProductStock>();
        products->push_back(ProductEntry(std::make_shared<Product>(Section::Alcohol, "Name", 100, VAT::A),2));
        REQUIRE_NOTHROW(Simulation<>(engine,
                                     100, 2,
                                     20, U8P(2, 4), U8P(0, 3),
                                     U8P(2, 4), U8P(2, 4), U8P(2, 4),
                                     std::move(products)));
    }
    SECTION("Parametrized invalid products")
    {
        auto engine = std::minstd_rand();
        std::shared_ptr<ProductStock> products = std::make_shared<ProductStock>();
        REQUIRE_THROWS_AS(Simulation<>(engine,
                                     100, 2,
                                     20, U8P(2, 4), U8P(0, 3),
                                     U8P(2, 4), U8P(2, 4), U8P(2, 4),
                                     std::move(products)),EmptyProductStockError);
    }
    SECTION("Parametrized invalid client spawn range")
    {
        auto engine = std::minstd_rand();
        std::shared_ptr<ProductStock> products = std::make_shared<ProductStock>();
        products->push_back(ProductEntry(std::make_shared<Product>(Section::Alcohol, "Name", 100, VAT::A),2));
        REQUIRE_THROWS_AS(Simulation<>(engine,
                                     100, 2,
                                     20, U8P(5, 4), U8P(0, 3),
                                     U8P(2, 4), U8P(2, 4), U8P(2, 4),
                                     std::move(products)),RangeError);
    }
    SECTION("Parametrized invalid client cart range")
    {
        auto engine = std::minstd_rand();
        std::shared_ptr<ProductStock> products = std::make_shared<ProductStock>();
        products->push_back(ProductEntry(std::make_shared<Product>(Section::Alcohol, "Name", 100, VAT::A),2));
        REQUIRE_THROWS_AS(Simulation<>(engine,
                                     100, 2,
                                     20, U8P(1, 4), U8P(4, 3),
                                     U8P(2, 4), U8P(2, 4), U8P(2, 4),
                                     std::move(products)),RangeError);
    }
    SECTION("Parametrized invalid register range")
    {
        auto engine = std::minstd_rand();
        std::shared_ptr<ProductStock> products = std::make_shared<ProductStock>();
        products->push_back(ProductEntry(std::make_shared<Product>(Section::Alcohol, "Name", 100, VAT::A),2));
        REQUIRE_THROWS_AS(Simulation<>(engine,
                                     100, 2,
                                     20, U8P(1, 4), U8P(1, 3),
                                     U8P(5, 4), U8P(2, 4), U8P(2, 4),
                                     std::move(products)),RangeError);
    }
    SECTION("Parametrized invalid register min")
    {
        auto engine = std::minstd_rand();
        std::shared_ptr<ProductStock> products = std::make_shared<ProductStock>();
        products->push_back(ProductEntry(std::make_shared<Product>(Section::Alcohol, "Name", 100, VAT::A),2));
        REQUIRE_THROWS_AS(Simulation<>(engine,
                                     100, 2,
                                     20, U8P(1, 4), U8P(1, 3),
                                     U8P(0, 4), U8P(2, 4), U8P(2, 4),
                                     std::move(products)),MinimumEmployeeError);
    }
    SECTION("Parametrized invalid assistant range")
    {
        auto engine = std::minstd_rand();
        std::shared_ptr<ProductStock> products = std::make_shared<ProductStock>();
        products->push_back(ProductEntry(std::make_shared<Product>(Section::Alcohol, "Name", 100, VAT::A),2));
        REQUIRE_THROWS_AS(Simulation<>(engine,
                                     100, 2,
                                     20, U8P(1, 4), U8P(1, 3),
                                     U8P(1, 4), U8P(5, 4), U8P(2, 4),
                                     std::move(products)),RangeError);
    }
    SECTION("Parametrized invalid assistant range")
    {
        auto engine = std::minstd_rand();
        std::shared_ptr<ProductStock> products = std::make_shared<ProductStock>();
        products->push_back(ProductEntry(std::make_shared<Product>(Section::Alcohol, "Name", 100, VAT::A),2));
        REQUIRE_THROWS_AS(Simulation<>(engine,
                                     100, 2,
                                     20, U8P(1, 4), U8P(1, 3),
                                     U8P(1, 4), U8P(0, 4), U8P(2, 4),
                                     std::move(products)),MinimumEmployeeError);
    }
    SECTION("Parametrized invalid storeman range")
    {
        auto engine = std::minstd_rand();
        std::shared_ptr<ProductStock> products = std::make_shared<ProductStock>();
        products->push_back(ProductEntry(std::make_shared<Product>(Section::Alcohol, "Name", 100, VAT::A),2));
        REQUIRE_THROWS_AS(Simulation<>(engine,
                                     100, 2,
                                     20, U8P(1, 4), U8P(1, 3),
                                     U8P(1, 4), U8P(1, 4), U8P(5, 4),
                                     std::move(products)),RangeError);
    }
    SECTION("Parametrized invalid storeman range")
    {
        auto engine = std::minstd_rand();
        std::shared_ptr<ProductStock> products = std::make_shared<ProductStock>();
        products->push_back(ProductEntry(std::make_shared<Product>(Section::Alcohol, "Name", 100, VAT::A),2));
        REQUIRE_THROWS_AS(Simulation<>(engine,
                                     100, 2,
                                     20, U8P(1, 4), U8P(1, 3),
                                     U8P(1, 4), U8P(1, 4), U8P(0, 4),
                                     std::move(products)),MinimumEmployeeError);
    }
    SECTION("Parametrized invalid product pointer")
    {
        auto engine = std::minstd_rand();
        std::shared_ptr<ProductStock> products;
        REQUIRE_THROWS_AS(Simulation<>(engine,
                                     100, 2,
                                     20, U8P(1, 4), U8P(1, 3),
                                     U8P(1, 4), U8P(1, 4), U8P(1, 4),
                                     std::move(products)),NullPtrError);
    }
    SECTION("Parametrized invalid product pointer")
    {
        auto engine = std::minstd_rand();
        std::shared_ptr<ProductStock> products = std::make_shared<ProductStock>();
        products->push_back(ProductEntry(nullptr,2));
        REQUIRE_THROWS_AS(Simulation<>(engine,
                                     100, 2,
                                     20, U8P(1, 4), U8P(1, 3),
                                     U8P(1, 4), U8P(1, 4), U8P(1, 4),
                                     std::move(products)),NullPtrError);
    }
}