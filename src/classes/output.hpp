#pragma once
#include <optional>
#include <fstream>
#include <iostream>
#include <chrono>
#include <thread>

// class for parallel cout and file << operations
class Output
{
private:
    std::ofstream file_;
    unsigned short millis_delay_;

public:
    Output(std::optional<const std::string> output_filename, const unsigned short &millis_delay = 250);
    template <typename T>
    Output &operator<<(const T &obj) noexcept;
    ~Output();
};

template <typename T>
inline Output &Output::operator<<(const T &obj) noexcept
{
    this->file_ << obj << std::endl;
    std::cout << obj << std::endl;
    std::this_thread::sleep_for(std::chrono::milliseconds(millis_delay_));
    return *this;
}
