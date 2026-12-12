#include "struct.hpp"
#include <vector>


class Simulation {
private:
    std::vector<Body> bodies;

    // This constant prevents gravity from approaching infinity.
    double softening = 0.01;
    double GRAVITAIONAL_CONSTANT = 6.6743e-11;

public:

    // Initialize the simulation.
    void init(std::vector<Body> bodies);

    // Calculates the acceleration
    void calculateAccelerations();

    // Advances time, updates position and velocity based on the the
    // interactions with other bodies. Defaults to 0.01 seconds per step
    void step(double dt = 0.01);
};
