#include "section.hpp"

std::ostream &operator<<(std::ostream &os, const Section &section)
{
    switch (section)
    {
    case Section::Entrance:
        return os << "Entrance";
    case Section::Dairy:
        return os << "Dairy";
    case Section::Snack:
        return os << "Snack";
    case Section::Fruit:
        return os << "Fruit";
    case Section::Vegetable:
        return os << "Vegetable";
    case Section::Meat:
        return os << "Meat";
    case Section::Hygiene:
        return os << "Hygiene";
    case Section::Drinks:
        return os << "Drinks";
    case Section::Alcohol:
        return os << "Alcohol";
    case Section::Registers:
        return os << "Cash Register";
    default:
        return os << "Undescribed";
    }
}