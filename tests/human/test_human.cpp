#include "../../includes/catch_amalgamated.hpp"
#include "../../src/classes/human/human.hpp"
TEST_CASE("Human init")
{
    SECTION("Valid init")
    {
        auto human = Human("John", "Man");
        REQUIRE(human.name() == "John");
        REQUIRE(human.surname() == "Man");
        // REQUIRE(human.id() == 0);
    }
    SECTION("Invalid init")
    {
        REQUIRE_THROWS_AS(Human("John", ""), std::invalid_argument);
        REQUIRE_THROWS_AS(Human("", "Man"), std::invalid_argument);
    }
}
