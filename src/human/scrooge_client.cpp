#include "scrooge_client.hpp"

Action ScroogeClient::pick_action(RandomType &random_engine)
{
    unsigned int random_num = random_engine();

    if (location == Location::Outside)
    {
        return this->handle_get_action_outside_shop(random_num);
    }
    // Calling pick action on a client at a service point shouldn't happen
    // Maybe we could throw an error
    if (location == Location::ServicePoint || location == Location::Unspecified)
    {
        return Action::Wait;
    }
    random_num %= 7;
    switch (random_num)
    {
    case 0:
        return Action::AskQuestion;
    case 1:
        set_random_location(random_engine);
        return Action::GoToLocation;
    case 2:
        return Action::GoToRegister;
    case 3:
    case 4:
    case 5:
        return Action::CheckPrice;
    case 6:
        return Action::PickProduct;
    default:
        return Action::Wait;
    }
}