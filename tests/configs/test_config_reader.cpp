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
    SECTION("Invalid second line")
    {
        auto cr = ConfigReader("../tests/configs/invalid_first_line.txt");
        REQUIRE_THROWS_AS(cr.create_simulation(), ConfigDataError);
    }
}
