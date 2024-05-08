#include <stdexcept>
#include <string>
class RegisterAmountError : public std::exception
{
private:
    std::string message;

public:
    // Constructor accepts a const char* that is used to set
    // the exception message
    RegisterAmountError(const std::string &msg);

    // Override the what() method to return our message
    const char *what() const throw();
};
class HelpdeskAmountError : public std::exception
{
private:
    std::string message;

public:
    // Constructor accepts a const char* that is used to set
    // the exception message
    HelpdeskAmountError(const std::string &msg);

    // Override the what() method to return our message
    const char *what() const throw();
};