#include "Cube.h"
#include <GLFW/glfw3.h>

const float cubeVertices[] = {
    // Przód (+Z)
    -1.0f, -1.0f,  1.0f,   1.0f, -1.0f,  1.0f,  -1.0f,  1.0f,  1.0f,   1.0f,  1.0f,  1.0f,
    // Tył (-Z)
     1.0f, -1.0f, -1.0f,  -1.0f, -1.0f, -1.0f,   1.0f,  1.0f, -1.0f,  -1.0f,  1.0f, -1.0f,
    // Lewo (-X)
    -1.0f, -1.0f, -1.0f,  -1.0f, -1.0f,  1.0f,  -1.0f,  1.0f, -1.0f,  -1.0f,  1.0f,  1.0f,
    // Prawo (+X)
     1.0f, -1.0f,  1.0f,   1.0f, -1.0f, -1.0f,   1.0f,  1.0f,  1.0f,   1.0f,  1.0f, -1.0f,
    // Góra (+Y)
    -1.0f,  1.0f,  1.0f,   1.0f,  1.0f,  1.0f,  -1.0f,  1.0f, -1.0f,   1.0f,  1.0f, -1.0f,
    // Dół (-Y)
    -1.0f, -1.0f, -1.0f,   1.0f, -1.0f, -1.0f,  -1.0f, -1.0f,  1.0f,   1.0f, -1.0f,  1.0f
};

const float cubeNormals[] = {
    // Przód (+Z)
     0.0f,  0.0f,  1.0f,   0.0f,  0.0f,  1.0f,   0.0f,  0.0f,  1.0f,   0.0f,  0.0f,  1.0f,
    // Tył (-Z)
     0.0f,  0.0f, -1.0f,   0.0f,  0.0f, -1.0f,   0.0f,  0.0f, -1.0f,   0.0f,  0.0f, -1.0f,
    // Lewo (-X)
    -1.0f,  0.0f,  0.0f,  -1.0f,  0.0f,  0.0f,  -1.0f,  0.0f,  0.0f,  -1.0f,  0.0f,  0.0f,
    // Prawo (+X)
     1.0f,  0.0f,  0.0f,   1.0f,  0.0f,  0.0f,   1.0f,  0.0f,  0.0f,   1.0f,  0.0f,  0.0f,
    // Góra (+Y)
     0.0f,  1.0f,  0.0f,   0.0f,  1.0f,  0.0f,   0.0f,  1.0f,  0.0f,   0.0f,  1.0f,  0.0f,
    // Dół (-Y)
     0.0f, -1.0f,  0.0f,   0.0f, -1.0f,  0.0f,   0.0f, -1.0f,  0.0f,   0.0f, -1.0f,  0.0f
};

const float cubeColors[] = {
    // Przód (czerwony)
    1.0f, 0.3f, 0.3f,  1.0f, 0.3f, 0.3f,  1.0f, 0.3f, 0.3f,  1.0f, 0.3f, 0.3f,
    // Tył (żółty)
    1.0f, 1.0f, 0.3f,  1.0f, 1.0f, 0.3f,  1.0f, 1.0f, 0.3f,  1.0f, 1.0f, 0.3f,
    // Lewo (zielony)
    0.3f, 1.0f, 0.3f,  0.3f, 1.0f, 0.3f,  0.3f, 1.0f, 0.3f,  0.3f, 1.0f, 0.3f,
    // Prawo (niebieski)
    0.3f, 0.5f, 1.0f,  0.3f, 0.5f, 1.0f,  0.3f, 0.5f, 1.0f,  0.3f, 0.5f, 1.0f,
    // Góra (cyjan)
    0.3f, 1.0f, 1.0f,  0.3f, 1.0f, 1.0f,  0.3f, 1.0f, 1.0f,  0.3f, 1.0f, 1.0f,
    // Dół (magenta)
    1.0f, 0.3f, 1.0f,  1.0f, 0.3f, 1.0f,  1.0f, 0.3f, 1.0f,  1.0f, 0.3f, 1.0f
};

const unsigned char cubeIndices[] = {
     0,  1,  2,   2,  1,  3, // Przód
     4,  5,  6,   6,  5,  7, // Tył
     8,  9, 10,  10,  9, 11, // Lewo
    12, 13, 14,  14, 13, 15, // Prawo
    16, 17, 18,  18, 17, 19, // Góra
    20, 21, 22,  22, 21, 23  // Dół
};

void Cube::draw() const {
    glEnableClientState(GL_VERTEX_ARRAY);
    glVertexPointer(3, GL_FLOAT, 0, cubeVertices);

    glEnableClientState(GL_NORMAL_ARRAY);
    glNormalPointer(GL_FLOAT, 0, cubeNormals);

    glEnableClientState(GL_COLOR_ARRAY);
    glColorPointer(3, GL_FLOAT, 0, cubeColors);

    const GLsizei indexCount = (GLsizei)(sizeof(cubeIndices) / sizeof(cubeIndices[0]));
    glDrawElements(GL_TRIANGLES, indexCount, GL_UNSIGNED_BYTE, cubeIndices);

    glDisableClientState(GL_VERTEX_ARRAY);
    glDisableClientState(GL_NORMAL_ARRAY);
    glDisableClientState(GL_COLOR_ARRAY);
}