#include <stdexcept> // replace with custom error inclusion?
#include <vector>
#include "human.hpp"

const std::vector<const std::string> NAMES = {"Adam", "Bob", "Charlie", "Dick", "Edward", "Felicia", "Greg", "Hannah", "Iris", "Jane", "Kate", "Leon", "Mark", "Noah", "Owen", "Patrick", "Quentin", "Rose", "Scarlet", "Todd", "U.E.", "Valentina", "Wilfred", "Xavier", "Yosef", "Zaria"};
const std::vector<const std::string> SURNAMES = {"Avarice", "Berry", "Cheese", "Doe", "Evergreen", "Fitzgerald", "Green", "Howard", "Instant", "June", "Kann", "Loud", "Maidenless", "Nevel", "Ostrich", "Precious", "Quinn", "Red", "Smith", "Tarantino", "Umbra", "Valentine", "White", "Xanthe", "Yareli", "Z"};

void Human::validate_name(const std::string &name)
{
    if (name.empty()) throw std::invalid_argument("Name cannot be empty");
}

unsigned int Human::n{0};

Human::Human(const std::string &first_name, const std::string &last_name)
{
    validate_name(first_name);
    validate_name(last_name);
    this->id = Human::n++;
    this->first_name = first_name;
    this->last_name = last_name;
}

Human::Human(RandomType &random_engine) : id{Human::n++}, first_name{NAMES[random_engine()%NAMES.size()]}, last_name{SURNAMES[random_engine()%SURNAMES.size()]} {}

void Human::set_first_name(const std::string &first_name)
{
    validate_name(first_name);
    this->first_name = first_name;
}

void Human::set_last_name(const std::string &last_name)
{
    validate_name(last_name);
    this->last_name = last_name;
}

const std::string &Human::get_first_name() const noexcept
{
    return this->first_name;
}

const std::string &Human::get_last_name() const noexcept
{
    return this->last_name;
}

const unsigned int &Human::get_id() const noexcept
{
    return this->id;
}

bool Human::operator==(const Human &rh) const noexcept
{
    return this->id == rh.get_id();
}

Human::~Human()
{
    --(Human::n);
}
