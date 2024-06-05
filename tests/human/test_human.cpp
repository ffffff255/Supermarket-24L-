#include "../../includes/catch_amalgamated.hpp"
#include "../../src/classes/human/human.hpp"
#include "../../src/classes/errors.hpp"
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
        REQUIRE_THROWS_AS(Human("John", ""), EmptyNameError);
        REQUIRE_THROWS_AS(Human("", "Man"), EmptyNameError);
    }
}
TEST_CASE("Equals operator")
{
    auto human = Human("John", "Man");
    auto human2 = Human("John", "Man");
    REQUIRE_FALSE(human2 == human);
}
TEST_CASE("Action completed")
{
    auto human = Human("John", "Man");
    REQUIRE(human.action_completed());
}
