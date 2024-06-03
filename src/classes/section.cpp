#include "section.hpp"

std::string str(const Section &section)
{
    switch (section)
    {
    case Section::Entrance:
        return "Entrance";
    case Section::BakedGoods:
        return "Baked Goods";
    case Section::Dairy:
        return "Dairy";
    case Section::Snack:
        return "Snack";
    case Section::Fruit:
        return "Fruit";
    case Section::Vegetable:
        return "Vegetable";
    case Section::Meat:
        return "Meat";
    case Section::Hygiene:
        return "Hygiene";
    case Section::Drink:
        return "Drink";
    case Section::Alcohol:
        return "Alcohol";
    case Section::Exit:
        return "Exit";
    default:
        return "Undescribed";
    }
}
