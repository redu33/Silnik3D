#include "PrimitiveRenderer.h"

void PrimitiveRenderer::drawArrays(GLenum mode, const std::vector<glm::vec3>& vertices, const std::vector<glm::vec3>& colors) {
    if (vertices.empty()) {
        return;
    }

    glEnableClientState(GL_VERTEX_ARRAY);
    glVertexPointer(3, GL_FLOAT, 0, vertices.data());

    const bool useColors = colors.size() >= vertices.size();
    if (useColors) {
        glEnableClientState(GL_COLOR_ARRAY);
        glColorPointer(3, GL_FLOAT, 0, colors.data());
    } else {
        glColor3f(1.0f, 1.0f, 1.0f);
    }

    glDrawArrays(mode, 0, (GLsizei)(vertices.size()));

    if (useColors) {
        glDisableClientState(GL_COLOR_ARRAY);
    }
    glDisableClientState(GL_VERTEX_ARRAY);
}

void PrimitiveRenderer::drawPoints(const std::vector<glm::vec3>& vertices, const std::vector<glm::vec3>& colors, float pointSize, bool smooth) {
    glPointSize(pointSize);
    if (smooth) {
        glEnable(GL_POINT_SMOOTH);
    }

    drawArrays(GL_POINTS, vertices, colors);

    if (smooth) {
        glDisable(GL_POINT_SMOOTH);
    }
    glPointSize(1.0f);
}

void PrimitiveRenderer::drawLines(const std::vector<glm::vec3>& vertices, const std::vector<glm::vec3>& colors, float lineWidth) {
    glLineWidth(lineWidth);
    drawArrays(GL_LINES, vertices, colors);
    glLineWidth(1.0f);
}

void PrimitiveRenderer::drawLineStrip(const std::vector<glm::vec3>& vertices, const std::vector<glm::vec3>& colors, float lineWidth) {
    glLineWidth(lineWidth);
    drawArrays(GL_LINE_STRIP, vertices, colors);
    glLineWidth(1.0f);
}

void PrimitiveRenderer::drawLineLoop(const std::vector<glm::vec3>& vertices, const std::vector<glm::vec3>& colors, float lineWidth) {
    glLineWidth(lineWidth);
    drawArrays(GL_LINE_LOOP, vertices, colors);
    glLineWidth(1.0f);
}

void PrimitiveRenderer::drawTriangles(const std::vector<glm::vec3>& vertices, const std::vector<glm::vec3>& colors) {
    drawArrays(GL_TRIANGLES, vertices, colors);
}

void PrimitiveRenderer::drawTriangleStrip(const std::vector<glm::vec3>& vertices, const std::vector<glm::vec3>& colors) {
    drawArrays(GL_TRIANGLE_STRIP, vertices, colors);
}

void PrimitiveRenderer::drawTriangleFan(const std::vector<glm::vec3>& vertices, const std::vector<glm::vec3>& colors) {
    drawArrays(GL_TRIANGLE_FAN, vertices, colors);
}

void PrimitiveRenderer::drawQuads(const std::vector<glm::vec3>& vertices, const std::vector<glm::vec3>& colors) {
    drawArrays(GL_QUADS, vertices, colors);
}