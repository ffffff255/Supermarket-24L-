#pragma once
#include <fstream>
#include "simulation.hpp"

template <typename R = std::minstd_rand, typename T = uint_fast32_t>
class ConfigReader
{
private:
    std::ifstream file_;

public:
    ConfigReader(const std::string &file_name);
    Simulation<R, T> create_simulation();
    ~ConfigReader();
};

template <typename R, typename T>
inline ConfigReader<R, T>::ConfigReader(const std::string &file_name) : file_{file_name}
{
    if (!this->file_.is_open())
        throw FileError("Failed to read config file");
}

template <typename R, typename T>
inline Simulation<R, T> ConfigReader<R, T>::create_simulation()
{
    std::string s;

    unsigned int max_ticks, spawn_interval; // tick info
    std::getline(this->file_, s);
    std::istringstream tmp;
    tmp.str(s);
    tmp >> max_ticks >> spawn_interval;
    if (tmp.fail())
        throw ConfigDataError("Config file has missing/invalid simulation tick data");

    unsigned short max_clients; // client spawn info
    std::string min_spawn, max_spawn, min_cart, max_cart;
    std::getline(this->file_, s);
    tmp.clear();
    tmp.str(s);
    tmp >> max_clients >> min_spawn >> max_spawn >> min_cart >> max_cart;
    if (tmp.fail())
        throw ConfigDataError("Config file has missing/invalid client spawn data");

    std::string min_cash, max_cash, min_ass, max_ass, min_store, max_store; // employee info
    std::getline(this->file_, s);
    tmp.clear();
    tmp.str(s);
    tmp >> min_cash >> max_cash >> min_ass >> max_ass >> min_store >> max_store;
    if (tmp.fail())
        throw ConfigDataError("Config file has missing/invalid employee data");

    std::shared_ptr<ProductStock> products = std::make_shared<ProductStock>(); // product info
    unsigned short amount;
    Section section;
    std::string name;
    unsigned int price;
    VAT tax_cat;
    std::getline(this->file_, s);
    while (this->file_)
    {
        tmp.clear();
        tmp.str(s);
        tmp >> amount >> section >> name >> price >> tax_cat;
        if (tmp.fail())
            throw ConfigDataError("Config file has missing/invalid product data");
        std::replace(name.begin(), name.end(), '_', ' ');
        products->emplace_back(std::make_shared<Product>(section, name, price, tax_cat), amount);
        std::getline(this->file_, s);
    }
    return Simulation(R(T(RAND_SEED)),
                      max_ticks, spawn_interval,
                      max_clients, U8P(std::stoi(min_spawn), std::stoi(max_spawn)), U8P(std::stoi(min_cart), std::stoi(max_cart)),
                      U8P(std::stoi(min_cash), std::stoi(max_cash)), U8P(std::stoi(min_ass), std::stoi(max_ass)), U8P(std::stoi(min_store), std::stoi(max_store)),
                      std::move(products));
}

template <typename R, typename T>
inline ConfigReader<R, T>::~ConfigReader()
{
    this->file_.close();
}

/*
config file format:
MAX_TICKS, SPAWN_INTERVAL   [tick info]
MAX_CLIENTS, SPAWN_RANGE, CART_RANGE    [client info]
CASHIER_RANGE, ASSISTANT_RANGE, STOREMAN_RANGE  [employee info]
PRODUCTS:   [while loop]
    AMOUNT, SECTION, NAME, PRICE, VAT
*/