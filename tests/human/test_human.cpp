#include "../../includes/catch_amalgamated.hpp"
#include "../../src/human/human.hpp"
TEST_CASE("Init")
{
    SECTION("Valid init")
    {
        auto human = Human("John", "Man", 1);
        REQUIRE(human.get_first_name() == "John");
        REQUIRE(human.get_last_name() == "Man");
        REQUIRE(human.get_id() == 1);
    }
    SECTION("Invalid init")
    {
        REQUIRE_THROWS_AS(Human("John", "", 1), std::invalid_argument);
        REQUIRE_THROWS_AS(Human("", "Man", 1), std::invalid_argument);
    }
}
