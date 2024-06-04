#include "client_action.hpp"

uint_fast8_t time(const ClientAction &action)
{
    switch (action)
    {
    case ClientAction::AskQuestion:
        return 5;
    case ClientAction::GoToLocation:
        return 3;
    case ClientAction::Leave:
        return 3;
    default:
        return 1;
    }
}