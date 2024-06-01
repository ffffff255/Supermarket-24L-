#pragma once
#include <ostream>
// scoped enum for supermarket sections
enum class Section : char
{
    Entrance,
    Dairy,
    Snack,
    Fruit,
    Vegetable,
    Meat,
    Hygiene,
    Drinks,
    Alcohol,
    Registers
};

std::ostream &operator<<(std::ostream &os, const Section &section);