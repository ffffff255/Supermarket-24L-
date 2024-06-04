#pragma once
#include <cstdint>
#include <string>
// scoped enum for supermarket sections
enum class Section : uint_fast8_t
{
    Undefined,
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
