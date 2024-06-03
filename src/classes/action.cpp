#include "action.hpp"

uint_fast8_t time(const Action &action)
{
    switch (action)
    {
    case Action::AskQuestion:
        return 5;
    case Action::GoToLocation:
        return 3;
    case Action::Leave:
        return 3;
    default:
        return 1;
    }
}