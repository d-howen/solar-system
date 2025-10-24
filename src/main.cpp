#include "Graphics.hpp"
#include "Simulation.hpp"
#include <chrono>
#include <thread>
#include <iostream>

int main() {
    try {
        // --- Initialisation ---
        Graphics gfx(1280, 720, "Solar System Simulation - C++23 + OpenGL");
        sim::Simulation sim;

        // --- Création de corps initiaux ---
        sim::Body sun;
        sun.mass = 1.989e30;
        //sun.radius = 6.9634e6 * 10.0f; // rendu agrandi
        sun.radius *= 1e4;
        sun.pos = {0, 0, 0};
        sun.vel = {0, 0, 0};
        sim.addBody(sun);

        sim::Body earth;
        earth.mass = 5.9722e24;
        //earth.radius = 6.371e6 * 100.0f;
        earth.radius *= 1e5;
        earth.pos = {1.496e11, 0, 0}; // 1 AU
        earth.vel = {0, 29780, 0};    // vitesse orbitale approximative
        sim.addBody(earth);

        sim::Body mars;
        mars.mass = 6.417e23;
        //mars.radius = 3.3895e6 * 80.0f;
        mars.radius *= 1e5;
        mars.pos = {2.279e11, 0, 0};
        mars.vel = {0, 24077, 0};
        sim.addBody(mars);

        bool running = true;
        double simDt = 60.0 * 60.0; // 1 hour physics step (seconds)
        float camDist = 2.5e11f;

        auto prev = std::chrono::high_resolution_clock::now();

        // --- Boucle principale ---
        while (!gfx.shouldClose()) {
            auto now = std::chrono::high_resolution_clock::now();
            std::chrono::duration<double> elapsed = now - prev;
            prev = now;
            double realDt = elapsed.count();

            gfx.pollEvents();

            if (running) {
                // Avance la physique avec sous-pas pour plus de stabilité
                double dt = simDt * sim.timeScale; // timeScale est dans sim
                const int substeps = 4;
                double subdt = dt / static_cast<double>(substeps);
                for (int i = 0; i < substeps; ++i) {
                    sim.step(subdt);
                }
            }

            gfx.render(sim);
            gfx.pumpImGui(sim, realDt, running, camDist);
            gfx.swapBuffers();

            // Limiter la boucle pour économiser CPU
            std::this_thread::sleep_for(std::chrono::milliseconds(8));
        }
    }
    catch (const std::exception& e) {
        std::cerr << "Fatal error: " << e.what() << std::endl;
        return EXIT_FAILURE;
    }

    return EXIT_SUCCESS;
}