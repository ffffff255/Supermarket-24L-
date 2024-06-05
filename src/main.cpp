#include "classes/config_reader.hpp"

int main(int argc, char *argv[]) // arguments: config_filepath, output_filepath, output_delay_ms
{
    std::string config_filepath{"config.txt"}, output_filepath{"output.txt"};
    unsigned short output_delay_ms{300};
    switch (argc)
    {
    default: // more arguments aren't excepted but shouldn't be a problem
    case 4:
        if (std::stoi(argv[3]) < 0)
            std::cerr << std::format("Invalid delay value: \"{}\", using default instead.\n", argv[3]);
        else
        {
            try
            {
                output_delay_ms = std::stoi(argv[3]);
            }
            catch(const std::invalid_argument& e)
            {
                std::cerr << std::format("Invalid delay value: \"{}\", using default instead.\n", argv[3]);
            }
        }
    case 3:
        output_filepath = argv[2];
    case 2:
        config_filepath = argv[1];
    case 1:
    // case 0 isn't really possible
        break;
    }
    Simulation<> sim;
    try
    {
        sim = ConfigReader<>(config_filepath).create_simulation();
    }
    catch(const std::exception& e)
    {
        std::cerr << std::format("Failed to load config, reason: {}.\nUsing default instead.", e.what());
    }
    try
    {
        sim.set_output(std::make_shared<Output>(output_filepath, output_delay_ms));
    }
    catch(const std::exception& e)
    {
        std::cerr << std::format("Failed to set output, reason: {}.\nOutput disabled.", e.what());
        return 0; // no reason to run in this simple program if output disabled
    }
    sim.run();
    return 0;
}