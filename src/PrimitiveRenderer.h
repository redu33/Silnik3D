#ifndef SILNIK3D_PRIMITIVERENDERER_H
#define SILNIK3D_PRIMITIVERENDERER_H

#include <GLFW/glfw3.h>
#include <glm.hpp>
#include <vector>

class PrimitiveRenderer {
public:
    void drawPoints(const std::vector<glm::vec3>& vertices, const std::vector<glm::vec3>& colors = {}, float pointSize = 1.0f, bool smooth = false);
    void drawLines(const std::vector<glm::vec3>& vertices, const std::vector<glm::vec3>& colors = {}, float lineWidth = 1.0f);
    void drawLineStrip(const std::vector<glm::vec3>& vertices, const std::vector<glm::vec3>& colors = {}, float lineWidth = 1.0f);
    void drawLineLoop(const std::vector<glm::vec3>& vertices, const std::vector<glm::vec3>& colors = {}, float lineWidth = 1.0f);
    void drawTriangles(const std::vector<glm::vec3>& vertices, const std::vector<glm::vec3>& colors = {});
    void drawTriangleStrip(const std::vector<glm::vec3>& vertices, const std::vector<glm::vec3>& colors = {});
    void drawTriangleFan(const std::vector<glm::vec3>& vertices, const std::vector<glm::vec3>& colors = {});
    void drawQuads(const std::vector<glm::vec3>& vertices, const std::vector<glm::vec3>& colors = {});
private:
    void drawArrays(GLenum mode, const std::vector<glm::vec3>& vertices, const std::vector<glm::vec3>& colors);
};

#endif //SILNIK3D_PRIMITIVERENDERER_H