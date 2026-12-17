#include "Engine.h"
#include <gtc/matrix_transform.hpp>
#include <gtc/type_ptr.hpp>
#include <iostream>

Engine::Engine(Config config){
    this->config = config;
}

Engine::~Engine() {
    shutdown();
}

bool Engine::init() {
    if (!glfwInit()) {
        printf("Blad inicjalizacji GLFW.");
        return false;
    }
    glfwInitialized = true;

    if (config.doubleBuffering) {
        glfwWindowHint(GLFW_DOUBLEBUFFER, GLFW_TRUE);
    } else {
        glfwWindowHint(GLFW_DOUBLEBUFFER, GLFW_FALSE);
    }

    if (config.depthBuffer) {
        glfwWindowHint(GLFW_DEPTH_BITS, 24);
    } else {
        glfwWindowHint(GLFW_DEPTH_BITS, 0);
    }

    GLFWmonitor* monitor = nullptr;
    if (config.fullscreen) {
        monitor = glfwGetPrimaryMonitor();
    }

    window = glfwCreateWindow(config.width, config.height, config.title.c_str(), monitor, nullptr);
    if (!window) {
        printf("Blad tworzenia okna.");
        shutdown();
        return false;
    }

    glfwMakeContextCurrent(window);
    glfwSwapInterval(0);

    if (config.depthBuffer) {
        glEnable(GL_DEPTH_TEST);
    } else {
        glDisable(GL_DEPTH_TEST);
    }

    glfwGetFramebufferSize(window, &fbWidth, &fbHeight);
    if (fbWidth > 0 && fbHeight > 0) {
        glViewport(0, 0, fbWidth, fbHeight);
        updateProjection();
    }

    running = true;
    return true;
}

bool Engine::isRunning() const {
    return running && window && !glfwWindowShouldClose(window);
}

void Engine::stop() {
    running = false;
    if (window) {
        glfwSetWindowShouldClose(window, GLFW_TRUE);
    }
}

void Engine::shutdown() {
    running = false;
    if (window) {
        glfwDestroyWindow(window);
        window = nullptr;
    }
    if (glfwInitialized) {
        glfwTerminate();
        glfwInitialized = false;
    }
}

void Engine::setClearColor(float r, float g, float b, float a) {
    config.clearColor = glm::vec4(r, g, b, a);
}

void Engine::clearScreen() {
    glClearColor(config.clearColor.r, config.clearColor.g, config.clearColor.b, config.clearColor.a);
    GLbitfield mask = GL_COLOR_BUFFER_BIT;
    if (config.depthBuffer) {
        mask |= GL_DEPTH_BUFFER_BIT;
    }
    glClear(mask);
}

void Engine::setProjection(ProjectionType type) {
    config.projection = type;
    updateProjection();
}

ProjectionType Engine::getProjectionType() const {
    return config.projection;
}

void Engine::setFPS(int fps) {
    if (config.FPS > 0) {
        config.FPS = fps;
    } else {
        config.FPS = 0;
    }
}

int Engine::getFPS() const {
    return config.FPS;
}

bool Engine::isKeyPressed(int key) {
    if (!window || !config.enableKeyboard || key < GLFW_KEY_SPACE || key > GLFW_KEY_LAST) {
        return false;
    }

    bool pressedNow = (glfwGetKey(window, key) == GLFW_PRESS);
    bool justPressed = pressedNow && !prevKeys[key];
    prevKeys[key] = pressedNow;
    return justPressed;
}

bool Engine::isKeyDown(int key) const {
    if (!window || !config.enableKeyboard || key < GLFW_KEY_SPACE || key > GLFW_KEY_LAST) {
        return false;
    }
    return glfwGetKey(window, key) == GLFW_PRESS;
}

bool Engine::isMousePressed(int button) {
    if (!window || !config.enableMouse || button < 0 || button > GLFW_MOUSE_BUTTON_LAST) {
        return false;
    }
    bool pressedNow = (glfwGetMouseButton(window, button) == GLFW_PRESS);
    bool justPressed = pressedNow && !prevMouseButtons[button];
    prevMouseButtons[button] = pressedNow;
    return justPressed;
}

bool Engine::isMouseDown(int button) const {
    if (!window || !config.enableMouse || button < 0 || button > GLFW_MOUSE_BUTTON_LAST) {
        return false;
    }
    return glfwGetMouseButton(window, button) == GLFW_PRESS;
}

void Engine::getCursorPos(double& x, double& y) const {
    if (!window || !config.enableMouse) {
        x = 0.0;
        y = 0.0;
        return;
    }
    glfwGetCursorPos(window, &x, &y);
}

void Engine::updateViewport() {
    if (!window) {
        return;
    }

    int newWidth = 0;
    int newHeight = 0;
    glfwGetFramebufferSize(window, &newWidth, &newHeight);

    if (newWidth != fbWidth || newHeight != fbHeight) {
        fbWidth = newWidth;
        fbHeight = newHeight;
        if (fbWidth > 0 && fbHeight > 0) {
            glViewport(0, 0, fbWidth, fbHeight);
            updateProjection();
        }
    }
}

void Engine::updateProjection() const {
    if (!window || fbHeight == 0) {
        return;
    }

    float aspect = static_cast<float>(fbWidth) / static_cast<float>(fbHeight);
    glm::mat4 projection;

    if (config.projection == ProjectionType::Perspective) {
        projection = glm::perspective(glm::radians(config.fov), aspect, config.zNear, config.zFar);
    } else {
        float halfH = config.orthoSize;
        float halfW = halfH * aspect;
        projection = glm::ortho(-halfW, halfW, -halfH, halfH, config.zNear, config.zFar);
    }

    glMatrixMode(GL_PROJECTION);
    glLoadMatrixf(glm::value_ptr(projection));
    glMatrixMode(GL_MODELVIEW);
}