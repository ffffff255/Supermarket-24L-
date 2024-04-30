#include "customer_service_point.hpp"
#include "../human/assistant.hpp"
#include <optional>

class HelpDesk : public CustomerServicePoint
{
public:
    HelpDesk();
    void assign_assistant(const Assistant &assistant);
    std::optional<std::shared_ptr<Client>> answer_question();
    void handle_client();
};