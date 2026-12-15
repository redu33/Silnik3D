#include <GLFW/glfw3.h>
#include <glm.hpp>
#include <gtc/matrix_transform.hpp>
#include <gtc/type_ptr.hpp>
#include <iostream>

int main() {
    // 1. Inicjalizacja GLFW
    if (!glfwInit()) {
        std::cerr << "Blad inicjalizacji GLFW\n";
        return -1;
    }

    GLFWwindow* window = glfwCreateWindow(800, 600, "Test: GLFW + OpenGL + GLM", nullptr, nullptr);
    if (!window) {
        std::cerr << "Blad tworzenia okna\n";
        glfwTerminate();
        return -1;
    }

    glfwMakeContextCurrent(window);
    glEnable(GL_DEPTH_TEST); // Włączenie bufora głębi (Z-buffer)

    // 2. Ustawienie rzutowania perspektywicznego przez GLM
    glm::mat4 projection = glm::perspective(glm::radians(60.0f), 800.0f / 600.0f, 0.1f, 100.0f);
    glMatrixMode(GL_PROJECTION);
    glLoadMatrixf(glm::value_ptr(projection));
    glMatrixMode(GL_MODELVIEW);

    // 3. Główna pętla renderowania
    while (!glfwWindowShouldClose(window)) {
        // Zamknięcie okna klawiszem ESC
        if (glfwGetKey(window, GLFW_KEY_ESCAPE) == GLFW_PRESS) {
            glfwSetWindowShouldClose(window, true);
        }

        glClearColor(0.12f, 0.14f, 0.18f, 1.0f);
        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

        // Przesunięcie obiektu w głąb ekranu (oś -Z) i obrót w czasie za pomocą GLM
        glm::mat4 modelView = glm::mat4(1.0f);
        modelView = glm::translate(modelView, glm::vec3(0.0f, -0.3f, -3.5f));
        modelView = glm::rotate(modelView, (float)glfwGetTime() * 1.5f, glm::vec3(0.0f, 1.0f, 0.0f));
        glLoadMatrixf(glm::value_ptr(modelView));

        // Rysowanie prostej kolorowej piramidy 3D
        glBegin(GL_TRIANGLES);
            // Przód (czerwony)
            glColor3f(1.0f, 0.2f, 0.2f);
            glVertex3f( 0.0f,  1.0f,  0.0f);
            glVertex3f(-1.0f, -1.0f,  1.0f);
            glVertex3f( 1.0f, -1.0f,  1.0f);

            // Prawo (zielony)
            glColor3f(0.2f, 1.0f, 0.2f);
            glVertex3f( 0.0f,  1.0f,  0.0f);
            glVertex3f( 1.0f, -1.0f,  1.0f);
            glVertex3f( 1.0f, -1.0f, -1.0f);

            // Tył (niebieski)
            glColor3f(0.2f, 0.4f, 1.0f);
            glVertex3f( 0.0f,  1.0f,  0.0f);
            glVertex3f( 1.0f, -1.0f, -1.0f);
            glVertex3f(-1.0f, -1.0f, -1.0f);

            // Lewo (żółty)
            glColor3f(1.0f, 1.0f, 0.2f);
            glVertex3f( 0.0f,  1.0f,  0.0f);
            glVertex3f(-1.0f, -1.0f, -1.0f);
            glVertex3f(-1.0f, -1.0f,  1.0f);
        glEnd();

        glfwSwapBuffers(window);
        glfwPollEvents();
    }

    glfwDestroyWindow(window);
    glfwTerminate();
    return 0;
}