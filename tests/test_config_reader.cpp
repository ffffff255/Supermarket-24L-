#include "../includes/catch_amalgamated.hpp"
#include "../src/classes/config_reader.hpp"

TEST_CASE("Init")
{
    REQUIRE_THROWS_AS(ConfigReader(""), FileError);
    REQUIRE_NOTHROW(ConfigReader("../config.txt"));
}
TEST_CASE("Create simulation")
{
    SECTION("Valid")
    {
        auto cr = ConfigReader("../config.txt");
        REQUIRE_NOTHROW(cr.create_simulation());
    }
    SECTION("Invalid first line")
    {
        auto cr = ConfigReader("../tests/configs/invalid_first_line.txt");
        REQUIRE_THROWS_AS(cr.create_simulation(), ConfigDataError);
    }
    // stoi error
    SECTION("Invalid second line")
    {
        auto cr = ConfigReader("../tests/configs/invalid_second_line.txt");
        REQUIRE_THROWS(cr.create_simulation());
    }
    SECTION("Invalid third line")
    {
        auto cr = ConfigReader("../tests/configs/invalid_third_line.txt");
        REQUIRE_THROWS_AS(cr.create_simulation(), ConfigDataError);
    }
    SECTION("Invalid product line")
    {
        auto cr = ConfigReader("../tests/configs/invalid_product_line.txt");
        REQUIRE_THROWS_AS(cr.create_simulation(), InputStreamError);
    }
}
