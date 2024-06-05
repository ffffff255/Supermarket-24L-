#pragma once
#include <random>
#include "human/employee.hpp"
#include "register.hpp"

template <typename T = uint_fast32_t>
using RegCollection = std::vector<std::shared_ptr<Register<T>>>;
using EmpCollection = std::vector<std::unique_ptr<Employee>>;

template <typename R = std::minstd_rand, typename T = uint_fast32_t>
class Supermarket
{
private:
    RegCollection<T> registers_;
    std::shared_ptr<ProductStock> product_stock_;
    std::shared_ptr<Output> output_obj_;
    EmpCollection employees_;
    std::shared_ptr<ClientList<T>> roaming_clients_;
    std::shared_ptr<ClientQueue<T>> help_queue_;
    ProductStock::iterator find_product_entry_(const std::shared_ptr<Product> &product) const;
    std::shared_ptr<Register<T>> get_least_popular_register_();
    void output_(const std::string &msg) const noexcept;

public:
    Supermarket(uint_fast8_t total_registers, std::shared_ptr<ProductStock> products_ptr);
    const RegCollection<T> &registers() const noexcept;
    const std::shared_ptr<ProductStock> &product_stock() const noexcept;
    const std::shared_ptr<Output> &output_obj() const noexcept;
    const std::shared_ptr<ClientQueue<T>> &help_queue() const noexcept;
    void set_output(const std::shared_ptr<Output> &output) noexcept;
    void add_employee(std::unique_ptr<Employee> employee);
    void add_client(std::unique_ptr<Client<T>> client);
    unsigned short total_clients() const noexcept;
    unsigned short total_employees() const noexcept;
    const std::shared_ptr<ClientList<T>> &roaming_clients() const noexcept;
    void client_actions(R &random_engine);
    std::shared_ptr<Product> random_product(R &random_engine) const noexcept;
    void commence_work();
    Price total_income() noexcept;
    void collect_receipts() noexcept;
};

template <typename R, typename T>
unsigned short Supermarket<R, T>::total_employees() const noexcept
{
    return this->employees_.size();
}

template <typename R, typename T>
inline const std::shared_ptr<ClientList<T>> &Supermarket<R, T>::roaming_clients() const noexcept
{
    return this->roaming_clients_;
}

template <typename R, typename T>
inline ProductStock::iterator Supermarket<R, T>::find_product_entry_(const std::shared_ptr<Product> &product) const
{
    if (product == nullptr)
        throw NullPtrError("Attempted to find nullptr product in supermarket stock");
    auto it{std::find_if(this->product_stock_->begin(), this->product_stock_->end(), [&](const ProductEntry &entry)
                         { return entry.first == product; })};
    if (it == this->product_stock_->end())
        throw ProductNotFoundError(*product);
    return it;
}

template <typename R, typename T>
inline std::shared_ptr<Register<T>> Supermarket<R, T>::get_least_popular_register_()
{
    auto cmp = [](const std::shared_ptr<Register<T>> &register1, const std::shared_ptr<Register<T>> &register2)
    {
        if (!register1->is_open())
            return false;
        if (!register2->is_open())
            return true;
        return register1->queue_len() < register2->queue_len();
    };
    auto result = *std::min_element(this->registers_.begin(), this->registers_.end(), cmp);
    if (!result->is_open())
        throw NoOpenRegistersError();
    return result;
}

template <typename R, typename T>
inline void Supermarket<R, T>::output_(const std::string &msg) const noexcept
{
    if (this->output_obj_!=nullptr)
        *this->output_obj_ << msg;
}

template <typename R, typename T>
Supermarket<R, T>::Supermarket(uint_fast8_t total_registers, std::shared_ptr<ProductStock> products_ptr) : roaming_clients_{std::make_shared<std::list<std::unique_ptr<Client<T>>>>()}, help_queue_{std::make_shared<ClientQueue<T>>()}
{
    if (total_registers == 0)
        throw MinimumEmployeeError("Supermarket must have at least 1 register");
    if (products_ptr==nullptr)
        throw NullPtrError("Supermarket received null product stock ptr");
    if (products_ptr->empty())
        throw EmptyProductStockError("Supermarket received empty product stock");
    for (const ProductEntry &entry : *products_ptr)
        if (entry.first == nullptr)
            throw NullPtrError("Supermarket received product stock with a nullptr entry");
    this->product_stock_ = products_ptr;
    while (total_registers != 0)
    {
        this->registers_.push_back(std::make_shared<Register<T>>());
        --total_registers;
    }
}

template <typename R, typename T>
inline const RegCollection<T> &Supermarket<R, T>::registers() const noexcept
{
    return this->registers_;
}

template <typename R, typename T>
inline const std::shared_ptr<ProductStock> &Supermarket<R, T>::product_stock() const noexcept
{
    return this->product_stock_;
}

template <typename R, typename T>
const std::shared_ptr<Output> &Supermarket<R, T>::output_obj() const noexcept
{
    return this->output_obj_;
}

template <typename R, typename T>
inline const std::shared_ptr<ClientQueue<T>> &Supermarket<R, T>::help_queue() const noexcept
{
    return this->help_queue_;
}

template <typename R, typename T>
inline void Supermarket<R, T>::set_output(const std::shared_ptr<Output> &output) noexcept
{
    this->output_obj_ = output;
}

template <typename R, typename T>
inline void Supermarket<R, T>::add_employee(std::unique_ptr<Employee> employee)
{
    if (employee == nullptr)
        throw NullPtrError("Supermarket received a null employee ptr");
    this->employees_.push_back(std::move(employee));
}

template <typename R, typename T>
inline void Supermarket<R, T>::add_client(std::unique_ptr<Client<T>> client)
{
    if (client == nullptr)
        throw NullPtrError("Supermarket received a null client ptr");
    this->roaming_clients_->push_back(std::move(client));
}

template <typename R, typename T>
unsigned short Supermarket<R, T>::total_clients() const noexcept // won't count clients in the middle of checkout, but that's fine, since they're already leaving
{
    unsigned short sum = this->roaming_clients_->size() + this->help_queue_->size();
    for (const auto &reg : this->registers_)
    {
        sum += reg->queue_len();
    }
    return sum;
}

template <typename R, typename T>
void Supermarket<R, T>::client_actions(R &random_engine)
{
    for (std::unique_ptr<Client<T>> &client : *(this->roaming_clients_))
    {
        client->pick_action(random_engine());
        switch (client->current_action())
        {
        case ClientAction::PickProduct:
            if (client->action_completed())
            {
                client->pick_desired_product(this->random_product(random_engine));
                this->output_(std::format("{} wants to buy {}\n", std::string(*client), std::string(*(client->desired_product()))));
            }
            else
                this->output_(std::format("{} is deciding what they want to buy\n", std::string(*client)));
            break;
        case ClientAction::AskQuestion:
            client->go_to(Section::Undefined); // abstract undefined location, suspend your disbelief in this superposition
            if (client->action_completed())
            {
                this->output_(std::format("{} approached an assistant, seeking help\n", std::string(*client)));
                this->help_queue_->push(std::move(client));
            }
            else
                this->output_(std::format("{} seems lost and is looking for help\n", std::string(*client)));
            break;
        case ClientAction::GoToLocation:
            if (client->action_completed())
            {
                client->go_to(client->desired_product()->section());
                this->output_(std::format("{} is now in the {} section\n", std::string(*client), str(client->current_location())));
            }
            else
                this->output_(std::format("{} is going to the {} section\n", std::string(*client), str(client->desired_product()->section())));
            break;
        case ClientAction::CheckPrice:
            if (client->action_completed())
                this->output_(std::format("{} checked the price of {}\n", std::string(*client), std::string(*(client->desired_product()))));
            else
                this->output_(std::format("{} is looking for the price of {}\n", std::string(*client), std::string(*(client->desired_product()))));
            break;
        case ClientAction::AddToCart:
            if (client->action_completed())
            {
                ProductStock::iterator entry_it = this->find_product_entry_(client->desired_product());
                if (entry_it->second == 0)
                    this->output_(std::format("{} wanted to add {} to their cart, but the stock's empty!\n", std::string(*client), std::string(*(client->desired_product()))));
                else
                {
                    --(entry_it->second);
                    client->add_to_cart(entry_it->first);
                    this->output_(std::format("{} has added {} to their cart\n", std::string(*client), std::string(*(client->desired_product()))));
                }
            }
            else
            {
                this->output_(std::format("{} is adding {} to their cart\n", std::string(*client), std::string(*(client->desired_product()))));
            }
            break;
        case ClientAction::Leave:
            if (client->cart_empty())
            {
                this->output_(std::format("{} left without buying anything!\n", std::string(*client)));
                client.reset();
            }
            else if (client->action_completed())
            {
                this->output_(std::format("{} reached the cash registers\n", std::string(*client)));
                client->go_to(Section::Exit);
                try
                {
                    this->get_least_popular_register_()->join_queue(std::move(client));
                }
                catch (const std::exception &e)
                {
                    if (this->output_obj_ != nullptr)
                        *this->output_obj_ << e.what() << '\n';
                    else
                        std::cerr << e.what() << '\n';
                }
            }
            else
            {
                this->output_(std::format("{} is heading towards the cash registers\n", std::string(*client)));
            }
            break;
        default:
            break;
        }
    }
    std::erase(*(this->roaming_clients_), nullptr);
}

template <typename R, typename T>
inline std::shared_ptr<Product> Supermarket<R, T>::random_product(R &random_engine) const noexcept
{
    return this->product_stock_->at(random_engine() % this->product_stock_->size()).first;
}

template <typename R, typename T>
inline void Supermarket<R, T>::commence_work()
{
    for (const auto &emp : this->employees_)
        emp->work(this->output_obj_);
}

template <typename R, typename T>
inline Price Supermarket<R, T>::total_income() noexcept
{
    Price sum{0};
    for (const auto &cash_register : this->registers_)
    {
        for (const auto &receipt : cash_register->receipts())
            sum += receipt->calculate_brutto_sum();
    }
    return sum;
}

template <typename R, typename T>
void Supermarket<R, T>::collect_receipts() noexcept
{
    Price brutto{0}, netto{0};
    std::unique_ptr<Receipt> current_receipt;
    for (auto &cash_register : this->registers_)
    {
        while (!cash_register->receipts().empty())
        {
            current_receipt = std::move(cash_register->pop_receipt());
            brutto += current_receipt->calculate_brutto_sum();
            netto += current_receipt->calculate_netto_sum();
        }
    }
    this->output_(std::format("Total income (tax included): {}\nTotal profit (tax excluded): {}\n", std::string(brutto), std::string(netto)));
}
