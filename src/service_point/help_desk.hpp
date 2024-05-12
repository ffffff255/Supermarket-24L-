#include "customer_service_point.hpp"
#include "../human/assistant.hpp"
#include <optional>

class HelpDesk : public CustomerServicePoint
{
public:
    HelpDesk() noexcept;
    void assign_assistant(std::unique_ptr<Assistant> assistant);
    std::optional<std::unique_ptr<Client>> answer_question();
    void handle_client();
};