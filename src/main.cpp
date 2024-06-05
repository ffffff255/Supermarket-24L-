#include "classes/config_reader.hpp"

int main(int argc, char *argv[]) // arguments: config_filepath, output_filepath, output_delay_ms
{
    std::string config_filepath{"config.txt"}, output_filepath{"output.txt"};
    unsigned short output_delay_ms{300};
    switch (argc)
    {
    default: // more arguments aren't excepted but shouldn't be a problem
    case 4:
        output_delay_ms = std::stoi(argv[3]);
    case 3:
        output_filepath = argv[2];
    case 2:
        config_filepath = argv[1];
    case 1:
    // case 0 isn't really possible
        break;
    }
    Simulation<> sim = ConfigReader<>(config_filepath).create_simulation();
    sim.set_output(std::make_shared<Output>(output_filepath, output_delay_ms));
    sim.run();
    return 0;
}