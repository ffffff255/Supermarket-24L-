#pragma once
#include <ostream>
#include <cstdint>
// scoped enum for supermarket sections
enum class Section : uint_fast8_t
{
    Entrance,
    Help,
    BakedGoods,
    Dairy,
    Snack,
    Fruit,
    Vegetable,
    Meat,
    Hygiene,
    Drink,
    Alcohol,
    Exit
};

std::string str(const Section &section);
