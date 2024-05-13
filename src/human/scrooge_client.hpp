#include "client.hpp"
class ScroogeClient : public Client
{
public:
    ScroogeClient();
    Action pick_action(RandomType &random_engine);
};