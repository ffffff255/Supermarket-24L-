#include <algorithm>
#include <vector>
#include <format>
#include "errors.hpp"
#include "section.hpp"

const std::vector<std::pair<Section, std::string>> section_string{
    {Section::Entrance, "Entrance"},
    {Section::BakedGoods, "Baked Goods"},
    {Section::Dairy, "Dairy"},
    {Section::Snack, "Snack"},
    {Section::Fruit, "Fruit"},
    {Section::Vegetable, "Vegetable"},
    {Section::Meat, "Meat"},
    {Section::Hygiene, "Hygiene"},
    {Section::Drink, "Drink"},
    {Section::Alcohol, "Alcohol"},
    {Section::Exit, "Exit"}};

std::string str(const Section &section)
{
    auto it = std::find_if(section_string.begin(), section_string.end(), [&](const std::pair<Section, std::string> &entry)
                           { return entry.first == section; });
    if (it == section_string.end()) return "Undescribed";
    return it->second;
}

std::istream &operator>>(std::istream &is, Section &section)
{
    std::string input_str;
    is >> input_str;
    std::replace(input_str.begin(), input_str.end(), '_', ' ');
    auto it = std::find_if(section_string.begin(), section_string.end(), [&](const std::pair<Section, std::string> &entry)
                           { return entry.second == input_str; });
    if (it == section_string.end()) throw InputStreamError(std::format("Invalid section input: \"{}\"", input_str));
    section = it->first;
    return is;
}
