#include "Graphics.hpp"
#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include <imgui.h>
#include <backends/imgui_impl_glfw.h>
#include <backends/imgui_impl_opengl3.h>
#include <iostream>
#include <fstream>
#include <sstream>
#include <cmath>

using math::Vec3;

struct Graphics::Impl{
    GLFWwindow* window{nullptr};
    unsigned int shaderProgram{0};
    unsigned int vao{0}, vbo{0}, ebo{0};
    int width, height;
    float camYaw=0, camPitch=0, lastX=0, lastY=0;
    bool firstMouse=true;
    float camDist = 50.0f;
    float cameDist = 5e11;
};

static std::string loadText(const char* path){
    std::ifstream ifs(path);
    if(!ifs) throw std::runtime_error(std::string("Cannot open shader: ") + path);
    std::stringstream ss;
    ss << ifs.rdbuf();
    return ss.str();
}

static unsigned int compileShader(const char* src, GLenum type){
    unsigned int shader = glCreateShader(type);
    glShaderSource(shader,1,&src,nullptr);
    glCompileShader(shader);
    int ok;
    glGetShaderiv(shader, GL_COMPILE_STATUS, &ok);
    if(!ok){
        char buf[1024];
        glGetShaderInfoLog(shader,1024,nullptr,buf);
        std::cerr<<"Shader compile error: "<<buf<<std::endl;
    }
    return shader;
}

static unsigned int createProgram(const char* vsSrc, const char* fsSrc){
    unsigned int vs = compileShader(vsSrc, GL_VERTEX_SHADER);
    unsigned int fs = compileShader(fsSrc, GL_FRAGMENT_SHADER);
    unsigned int prog = glCreateProgram();
    glAttachShader(prog, vs);
    glAttachShader(prog, fs);
    glLinkProgram(prog);
    int ok;
    glGetProgramiv(prog, GL_LINK_STATUS, &ok);
    if(!ok){
        char buf[1024];
        glGetProgramInfoLog(prog,1024,nullptr,buf);
        std::cerr<<"Program link error: "<<buf<<std::endl;
    }
    glDeleteShader(vs);
    glDeleteShader(fs);
    return prog;
}

// Simple UV sphere generator (positions only)
static void makeSphere(std::vector<float>& vertices, std::vector<unsigned int>& indices, int rings=16, int sectors=32){
    for(int r=0;r<=rings;++r){
        double v = (double)r / rings;
        double phi = v * M_PI;
        for(int s=0;s<=sectors;++s){
            double u = (double)s / sectors;
            double theta = u * M_PI * 2;
            float x = (float)(std::sin(phi)*std::cos(theta));
            float y = (float)std::cos(phi);
            float z = (float)(std::sin(phi)*std::sin(theta));
            vertices.push_back(x);
            vertices.push_back(y);
            vertices.push_back(z);
        }
    }
    for(int r=0;r<rings;++r){
        for(int s=0;s<sectors;++s){
            int cur = r * (sectors+1) + s;
            int next = (r+1)*(sectors+1) + s;
            indices.push_back(cur);
            indices.push_back(next);
            indices.push_back(cur+1);
            indices.push_back(cur+1);
            indices.push_back(next);
            indices.push_back(next+1);
        }
    }
}

Graphics::Graphics(int width,int height,const std::string& title){
    p = new Impl();
    p->width = width;
    p->height = height;
    if(!glfwInit()) throw std::runtime_error("GLFW init failed");
    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);
#ifdef __APPLE__
    glfwWindowHint(GLFW_OPENGL_FORWARD_COMPAT, GL_TRUE);
#endif
    p->window = glfwCreateWindow(width,height,title.c_str(),nullptr,nullptr);
    if(!p->window) throw std::runtime_error("Failed to create GLFW window");
    glfwMakeContextCurrent(p->window);
    glfwSwapInterval(1);
    if(!gladLoadGLLoader((GLADloadproc)glfwGetProcAddress))
        throw std::runtime_error("Failed to init GLAD");

    // ImGui init
    IMGUI_CHECKVERSION();
    ImGui::CreateContext();
    ImGui::StyleColorsDark();
    ImGui_ImplGlfw_InitForOpenGL(p->window, true);
    ImGui_ImplOpenGL3_Init("#version 330 core");

    // shaders
    std::string vs = loadText("shaders/sphere.vert.glsl");
    std::string fs = loadText("shaders/sphere.frag.glsl");
    p->shaderProgram = createProgram(vs.c_str(), fs.c_str());

    // sphere mesh
    std::vector<float> verts;
    std::vector<unsigned int> inds;
    makeSphere(verts, inds, 16, 32);

    glGenVertexArrays(1, &p->vao);
    glGenBuffers(1, &p->vbo);
    glGenBuffers(1, &p->ebo);
    glBindVertexArray(p->vao);
    glBindBuffer(GL_ARRAY_BUFFER, p->vbo);
    glBufferData(GL_ARRAY_BUFFER, verts.size()*sizeof(float), verts.data(), GL_STATIC_DRAW);
    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, p->ebo);
    glBufferData(GL_ELEMENT_ARRAY_BUFFER, inds.size()*sizeof(unsigned int), inds.data(), GL_STATIC_DRAW);
    glEnableVertexAttribArray(0);
    glVertexAttribPointer(0,3,GL_FLOAT,GL_FALSE,3*sizeof(float),(void*)0);
    glBindVertexArray(0);

    glEnable(GL_DEPTH_TEST);
}

Graphics::~Graphics(){
    ImGui_ImplOpenGL3_Shutdown();
    ImGui_ImplGlfw_Shutdown();
    ImGui::DestroyContext();
    if(p->vao) glDeleteVertexArrays(1,&p->vao);
    if(p->vbo) glDeleteBuffers(1,&p->vbo);
    if(p->ebo) glDeleteBuffers(1,&p->ebo);
    if(p->shaderProgram) glDeleteProgram(p->shaderProgram);
    if(p->window) glfwDestroyWindow(p->window);
    glfwTerminate();
    delete p;
}

bool Graphics::shouldClose() const { return glfwWindowShouldClose(p->window); }
void Graphics::pollEvents(){ glfwPollEvents(); }
void Graphics::swapBuffers(){ glfwSwapBuffers(p->window); }

void Graphics::pumpImGui(sim::Simulation& sim, double dt, bool& running, float& cameraDistance){
    ImGui_ImplOpenGL3_NewFrame();
    ImGui_ImplGlfw_NewFrame();
    ImGui::NewFrame();
    ImGui::Begin("Simulation");
    if(ImGui::Button(running?"Pause":"Play")) running = !running;
    ImGui::SameLine();
    if(ImGui::Button("Add random body")){
        sim::Body b;
        b.mass = 1e24;
        b.pos = { (rand()%1000-500)*1e6, 0, (rand()%1000-500)*1e6 };
        b.vel = {0, 1e3, 0};
        b.radius = 1.0f;
        sim.addBody(b);
    }
    //ImGui::SliderDouble("G", &sim.G, 1e-5, 1e5);
    //ImGui::SliderDouble("softening", &sim.softening, 0.0, 1e6);
    //ImGui::SliderDouble("timeScale", &sim.timeScale, 0.0, 10000.0);

    {
        double minG = 1e-5, maxG = 1e5;
        ImGui::SliderScalar("G", ImGuiDataType_Double, &sim.G, &minG, &maxG, "%.6g");
    }
    {
        double minSoft = 0.0, maxSoft = 1e6;
        ImGui::SliderScalar("softening", ImGuiDataType_Double, &sim.softening, &minSoft, &maxSoft, "%.6g");
    }
    {
        double minT = 0.0, maxT = 10000.0;
        ImGui::SliderScalar("timeScale", ImGuiDataType_Double, &sim.timeScale, &minT, &maxT, "%.6g");
    }

    ImGui::Text("Bodies: %zu", sim.bodies.size());
    ImGui::SliderFloat("Camera distance", &cameraDistance, 1.0f, 1e6f);
    ImGui::End();
    ImGui::Render();
    ImGui_ImplOpenGL3_RenderDrawData(ImGui::GetDrawData());
}

void Graphics::render(const sim::Simulation& sim){
    glViewport(0,0,p->width,p->height);
    glClearColor(0.02f,0.02f,0.03f,1.0f);
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

    glUseProgram(p->shaderProgram);

    //math::Vec3 eye{0,0,(double)p->camDist};
    math::Vec3 eye{0,0, p->cameDist};
    math::Vec3 center{0,0,0};
    math::Mat4 view = math::Mat4::lookAt(eye, center, {0,1,0});
    math::Mat4 proj = math::Mat4::perspective(45.0 * M_PI/180.0, (double)p->width / p->height, 1e7, 1e13);

    int locV = glGetUniformLocation(p->shaderProgram, "uView");
    int locP = glGetUniformLocation(p->shaderProgram, "uProj");
    float vf[16], pf[16];
    for(int i=0;i<16;++i){ vf[i] = (float)view.m[i]; pf[i] = (float)proj.m[i]; }
    glUniformMatrix4fv(locV,1,GL_FALSE,vf);
    glUniformMatrix4fv(locP,1,GL_FALSE,pf);

    glBindVertexArray(p->vao);
    for(const auto &b : sim.bodies){
        float model[16] = {
            (float)b.radius,0,0,0,
            0,(float)b.radius,0,0,
            0,0,(float)b.radius,0,
            (float)b.pos.x,(float)b.pos.y,(float)b.pos.z,1
        };
        int locM = glGetUniformLocation(p->shaderProgram, "uModel");
        glUniformMatrix4fv(locM,1,GL_FALSE,model);
        int locColor = glGetUniformLocation(p->shaderProgram, "uColor");
        float c = std::min(1.0, std::log10(b.mass+1e-9)/9.0);
        glUniform3f(locColor, 0.3f + c*0.7f, 0.4f, 0.8f - c*0.5f);
        glDrawElements(GL_TRIANGLES, 3072, GL_UNSIGNED_INT, 0);
    }
    glBindVertexArray(0);
}
