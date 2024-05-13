#include "client.hpp"
class NewClient : public Client
{
public:
    NewClient();
    Action pick_action(RandomType &random_engine);
};