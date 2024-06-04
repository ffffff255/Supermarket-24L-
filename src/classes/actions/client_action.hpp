#pragma once
#include <cstdint>

enum class ClientAction : uint_fast8_t
{
    Enter, // implied completed default action upon construction
    PickProduct,
    AskQuestion,
    GoToLocation,
    CheckPrice,
    AddToCart,
    Leave,
};

uint_fast8_t time(const ClientAction &action);