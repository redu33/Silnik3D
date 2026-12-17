#ifndef SILNIK3D_ENGINE_H
#define SILNIK3D_ENGINE_H

#include <GLFW/glfw3.h>
#include <glm.hpp>
#include <string>

enum ProjectionType {Perspective, Orthogonal}; // perspektywiczne, ortogonalne (jakby 2D)

struct Config {
    std::string title = "Silnik 3D";
    int width = 1280;
    int height = 720;
    bool fullscreen = false;
    int FPS = 60;

    bool doubleBuffering = true;
    bool depthBuffer = true;

    bool enableKeyboard = true;
    bool enableMouse = true;

    ProjectionType projection = ProjectionType::Perspective;
    float fov = 60.0f;
    float zNear = 0.1f;
    float zFar = 100.0f;
    float orthoSize = 4.0f;

    glm::vec4 clearColor = {0.0f, 0.0f, 0.0f, 1.0f};
};

class Engine {
public:
    Engine(Config config);
    ~Engine();

    bool init();
    bool isRunning() const;
    void stop();
    void shutdown();
    void setClearColor(float r, float g, float b, float a = 1.0f);
    void clearScreen();
    void setProjection(ProjectionType type);
    ProjectionType getProjectionType() const;
    void setFPS(int fps);
    int getFPS() const;

    bool isKeyPressed(int key);
    bool isKeyDown(int key) const;
    bool isMousePressed(int button);
    bool isMouseDown(int button) const;
    void getCursorPos(double& x, double& y) const;

    void updateViewport();

    GLFWwindow* getWindow() const{
        return window;
    }

private:
    Config config;
    GLFWwindow* window = nullptr;
    bool glfwInitialized = false;
    bool running = false;

    int fbWidth = 0;
    int fbHeight = 0;
    bool prevKeys[GLFW_KEY_LAST + 1] = {};
    bool prevMouseButtons[GLFW_MOUSE_BUTTON_LAST + 1] = {};

    void updateProjection() const;
};

#endif //SILNIK3D_ENGINE_H