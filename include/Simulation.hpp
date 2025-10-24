#pragma once
#include "math/Vec3.hpp"
#include <vector>


namespace sim {
    using math::Vec3;


    struct Body {
        double mass{1.0};
        Vec3 pos{0,0,0};
        Vec3 vel{0,0,0};
        Vec3 acc{0,0,0};
        float radius{1.0f};
    };


    class Simulation {
        public:
        std::vector<Body> bodies;
        double G = 6.67430e-11; // default: SI
        double softening = 1e3; // meters
        double timeScale = 1.0; // speed multiplier


        Simulation();
        void step(double dt);
        void computeAccelerations();
        void addBody(const Body& b);
        void reset();
    };


} // namespace sim