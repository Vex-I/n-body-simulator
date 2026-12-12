#include "simulator.hpp"
#include <math.h>


float dot(Vec3& a, Vec3& b) {
   return (a.x * b.x) + (a.y * b.y) + (a.z * b.z);
}

void Simulation::calculateAccelerations() {
    for (size_t i = 0; i < bodies.size(); ++i) {
        Vec3 acceleration{0, 0, 0};

        for (size_t j = 0; j < bodies.size(); ++j) {
            if (i == j) continue;

            Vec3 r = bodies[j].position - bodies[i].position;

            double distSq = r.lengthSquared() + softening * softening;
            double invDist = 1.0 / std::sqrt(distSq);

            double factor =
                GRAVITAIONAL_CONSTANT*
                bodies[j].mass *
                invDist * invDist * invDist;

            acceleration += r * factor;
        }

        bodies[i].acceleration = acceleration;
    }
}

// This function uses Velocity Verlet to simulate the positions. One caveat of
// this is that the calculated forces is entirely dependent on position (which
// is fine for the the thing I'm making, but I would need to do implement some
// different algorithm if I'm taking that step.) Also, it might be fun to
// experiment with explicit Euler / Leapfrog later on.
//
// TODO: Move the algorithm out of Simulator
void Simulation::step(double dt) {
    std::vector<Vec3> oldAccelerations;

    // Preserves the previous state before overwrting it.
    oldAccelerations.reserve(bodies.size());

    // Preserve previous accelerations
    for (const auto& body : bodies) {
        oldAccelerations.push_back(body.acceleration);
    }

    // Update positions
    for (auto& body : bodies) {
        body.position += body.velocity * dt
                       + body.acceleration * (0.5 * dt * dt);
    }

    // Calculate new accelerations
    calculateAccelerations();

    // Update velocities
    for (size_t i = 0; i < bodies.size(); ++i) {
        bodies[i].velocity +=
            (oldAccelerations[i] + bodies[i].acceleration) * (0.5 * dt);
    }
}

