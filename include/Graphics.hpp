#pragma once
#include <string>
#include <vector>
#include "math/Vec3.hpp"
#include "math/Mat4.hpp"
#include "Simulation.hpp"


struct GLFWwindow;


class Graphics {
    public:
    Graphics(int width, int height, const std::string& title);
    ~Graphics();
    bool shouldClose() const;
    void pollEvents();
    void swapBuffers();
    void render(const sim::Simulation& sim);
    void pumpImGui(sim::Simulation& sim, double dt, bool& running, float& cameraDistance);


    private:
    struct Impl;
    Impl* p;
};