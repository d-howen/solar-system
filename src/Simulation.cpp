#include "Simulation.hpp"
#include <cmath>


namespace sim {


    Simulation::Simulation() {
        bodies.clear();
    }


    void Simulation::addBody(const Body& b){ bodies.push_back(b); }


    void Simulation::reset(){ bodies.clear(); }


    void Simulation::computeAccelerations(){
        // zero
        for(auto &b : bodies) b.acc = {0,0,0};
        const double eps2 = softening*softening;
        const size_t n = bodies.size();
        for(size_t i=0;i<n;++i){
            for(size_t j=i+1;j<n;++j){
                Vec3 d = bodies[j].pos - bodies[i].pos;
                double r2 = d.norm2() + eps2;
                double invr = 1.0 / std::sqrt(r2);
                double invr3 = invr*invr*invr;
                Vec3 force = d * (G * bodies[j].mass * invr3);
                bodies[i].acc += force / bodies[i].mass;
                bodies[j].acc -= force / bodies[j].mass;
            }
        }
    }


    void Simulation::step(double dt){
        if(bodies.empty()) return;
        // Velocity Verlet
        // 1) r_{t+dt} = r_t + v_t*dt + 0.5*a_t*dt^2
        for(auto &b : bodies){
            b.pos += b.vel * dt + b.acc * (0.5 * dt * dt);
        }
        // save old accelerations
        std::vector<Vec3> a_old; a_old.reserve(bodies.size());
        for(auto &b : bodies) a_old.push_back(b.acc);


        // 2) compute new accelerations at r_{t+dt}
        computeAccelerations();

        // 3) v_{t+dt} = v_t + 0.5*(a_old + a_new)*dt
        for(size_t i=0;i<bodies.size();++i){
            bodies[i].vel += (a_old[i] + bodies[i].acc) * (0.5 * dt);
        }
    }


} // namespace sim