#include "Engine.h"
#include "Cube.h"
#include "PrimitiveRenderer.h"
#include <gtc/matrix_transform.hpp>
#include <gtc/type_ptr.hpp>
#include <iostream>

void drawAllPrimitives(PrimitiveRenderer renderer) {
    // 1 punkt
    renderer.drawPoints(
        {{-2.7f, 1.3f, 0.0f}},
        {}, 10.0f, true
    );

    // 1 odcinek
    renderer.drawLines(
        {{-0.8f, 0.7f, 0.0f}, {0.5f, 1.8f, 0.0f}},
        {}, 3.0f
    );

    // łamana linia otwarta
    renderer.drawLineStrip(
        {{1.9f, 0.8f, 0.0f}, {2.6f, 1.9f, 0.0f}, {3.5f, 1.1f, 0.0f}},
        {}, 3.0f
    );

    // łamana linia zamknięta
    renderer.drawLineLoop(
        {{-3.4f, -1.7f, 0.0f}, {-2.0f, -1.9f, 0.0f}, {-2.8f, -0.5f, 0.0f}},
        {}, 3.0f
    );

    // 1 trójkąt
    renderer.drawTriangles(
        {{-0.8f, -1.8f, 0.0f}, {0.7f, -1.5f, 0.0f}, {-0.2f, -0.4f, 0.0f}}
    );

    // 1 czworokąt
    renderer.drawQuads(
        {{2.0f, -1.9f, 0.0f}, {3.5f, -1.6f, 0.0f}, {3.4f, -0.5f, 0.0f}, {1.8f, -0.7f, 0.0f}}
    );
}

int main() {
    Config config;
    Engine engine(config);
    if (!engine.init()) {
        return -1;
    }

    GLFWwindow* window = engine.getWindow();

    Cube cube;
    PrimitiveRenderer renderer;
    bool showPrimitives = false;
    bool altBackground = false;

    float rotX = 20.0f;
    float rotY = -30.0f;
    float zoom = 0.0f;

    double lastMouseX = 0.0;
    double lastMouseY = 0.0;

    int frameCounter = 0;
    float fpsTimer = 0.0f;
    double lastTime = glfwGetTime();

    while (engine.isRunning()) {
        double currentTime = glfwGetTime();
        double elapsed = currentTime - lastTime;
        int targetFPS = engine.getFPS();
        double frameTime = (targetFPS > 0) ? (1.0 / targetFPS) : 0.0;

        if (elapsed >= frameTime) {
            float dt = (float)(elapsed);
            lastTime = currentTime;

            if (engine.isKeyPressed(GLFW_KEY_ESCAPE)) {
                engine.stop();
                break;
            }

            if (engine.isKeyPressed(GLFW_KEY_SPACE)) {
                showPrimitives = !showPrimitives;
            }

            if (engine.isKeyPressed(GLFW_KEY_P)) {
                engine.setProjection(ProjectionType::Perspective);
                std::cout << "Perspektywiczne\n";
            }
            if (engine.isKeyPressed(GLFW_KEY_O)) {
                engine.setProjection(ProjectionType::Orthogonal);
                std::cout << "Ortogonalne\n";
            }

            if (engine.isKeyPressed(GLFW_KEY_C)) {
                altBackground = !altBackground;
                if (altBackground) {
                    engine.setClearColor(0.25f, 0.12f, 0.16f, 1.0f);
                } else {
                    engine.setClearColor(0.12f, 0.14f, 0.18f, 1.0f);
                }
            }

            if (engine.isKeyPressed(GLFW_KEY_1)) {
                engine.setFPS(15);
                std::cout << "FPS: 15\n";
            }
            if (engine.isKeyPressed(GLFW_KEY_2)) {
                engine.setFPS(30);
                std::cout << "FPS: 30\n";
            }
            if (engine.isKeyPressed(GLFW_KEY_3)) {
                engine.setFPS(60);
                std::cout << "FPS: 60\n";
            }

            const float keyRotSpeed = 90.0f * dt;
            if (engine.isKeyDown(GLFW_KEY_LEFT))  rotY -= keyRotSpeed;
            if (engine.isKeyDown(GLFW_KEY_RIGHT)) rotY += keyRotSpeed;
            if (engine.isKeyDown(GLFW_KEY_UP))    rotX -= keyRotSpeed;
            if (engine.isKeyDown(GLFW_KEY_DOWN))  rotX += keyRotSpeed;

            const float zoomSpeed = 4.0f * dt;
            if (engine.isKeyDown(GLFW_KEY_W)) zoom += zoomSpeed;
            if (engine.isKeyDown(GLFW_KEY_S)) zoom -= zoomSpeed;

            if (engine.isMousePressed(GLFW_MOUSE_BUTTON_LEFT)) {
                engine.getCursorPos(lastMouseX, lastMouseY);
                std::cout << "Kliknieto LPM\n";
            }
            if (engine.isMouseDown(GLFW_MOUSE_BUTTON_LEFT)) {
                double mx = 0.0;
                double my = 0.0;
                engine.getCursorPos(mx, my);
                rotY += (float)(mx - lastMouseX) * 0.4f;
                rotX += (float)(my - lastMouseY) * 0.4f;
                lastMouseX = mx;
                lastMouseY = my;
            } else {
                rotY += 25.0f * dt;
            }

            frameCounter++;
            fpsTimer += dt;
            if (fpsTimer >= 1.0f) {
                std::cout << "Aktualne FPS: " << frameCounter << "\n";
                frameCounter = 0;
                fpsTimer -= 1.0f;
            }

            engine.updateViewport();
            engine.clearScreen();

            glMatrixMode(GL_MODELVIEW);
            glLoadIdentity();

            if (showPrimitives) {
                glm::mat4 mv = glm::translate(glm::mat4(1.0f), glm::vec3(0.0f, 0.0f, -6.0f + zoom));
                glLoadMatrixf(glm::value_ptr(mv));
                drawAllPrimitives(renderer);
            } else {
                glm::mat4 mv = glm::mat4(1.0f);
                mv = glm::translate(mv, glm::vec3(0.0f, 0.0f, -6.0f + zoom));
                mv = glm::rotate(mv, glm::radians(rotX), glm::vec3(1.0f, 0.0f, 0.0f));
                mv = glm::rotate(mv, glm::radians(rotY), glm::vec3(0.0f, 1.0f, 0.0f));
                glLoadMatrixf(glm::value_ptr(mv));
                cube.draw();
            }

            if (config.doubleBuffering) {
                glfwSwapBuffers(window);
            } else {
                glFlush();
            }

            glfwPollEvents();
        } else {
            glfwWaitEventsTimeout(frameTime - elapsed);
        }
    }

    return 0;
}