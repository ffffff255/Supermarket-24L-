#include "classes/simulation.hpp"
int main(int argc, char *argv[])
{
    Simulation sim;
    switch (argc)
    {
    case 2:
        sim = Simulation(argv[1]);
        break;
    case 3:
        sim = Simulation(argv[1], argv[2]);
        break;
    case 4:
        try
        {
            unsigned int delay = std::stoi(argv[3]);
            sim = Simulation(argv[1], argv[2], delay);
            break;
        }
        catch (const std::exception &e)
        {
            std::cerr << e.what() << '\n';
            sim = Simulation();
        }

    default:
        sim = Simulation();
        break;
    }

    sim.run();
    return 0;
}