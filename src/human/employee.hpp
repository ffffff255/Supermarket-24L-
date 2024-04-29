#include "human.hpp"
#include "client.hpp"
#pragma once
class Employee : public Human
{
public:
    using Human::Human;
    virtual void handle_client(Client &client);
    virtual ~Employee();
};