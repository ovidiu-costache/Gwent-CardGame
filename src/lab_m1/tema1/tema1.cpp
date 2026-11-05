#include "lab_m1/tema1/tema1.h"

#include <algorithm>
#include <cmath>
#include <vector>

namespace
{
    constexpr float logicWidth = 16.0f;
    constexpr float logicHeight = 9.0f;

    // Scriu valorile pe coloane
    glm::mat3 Translate(float x, float y)
    {
        return glm::mat3(1, 0, 0,
                         0, 1, 0,
                         x, y, 1);
    }

    glm::mat3 Rotate(float angle)
    {
        const float c = std::cos(angle);
        const float s = std::sin(angle);
        return glm::mat3(c, s, 0,
                         -s, c, 0,
                         0, 0, 1);
    }

    glm::mat3 Scale(float x, float y)
    {
        return glm::mat3(x, 0, 0,
                         0, y, 0,
                         0, 0, 1);
    }
}

void m1::Tema1::Init()
{
    GetCameraInput()->SetActive(false);

    const glm::vec3 color(0.20f, 0.78f, 0.72f);
    const std::vector<VertexFormat> vertices = {
        VertexFormat(glm::vec3(-0.5f, -0.5f, 0), color),
        VertexFormat(glm::vec3( 0.5f, -0.5f, 0), color),
        VertexFormat(glm::vec3( 0.5f,  0.5f, 0), color),
        VertexFormat(glm::vec3(-0.5f,  0.5f, 0), color)
    };
    const std::vector<unsigned int> indices = { 0, 1, 2, 0, 2, 3 };

    Mesh* rectangle = new Mesh("tema1_rectangle");
    rectangle->InitFromData(vertices, indices);
    AddMeshToList(rectangle);
}

void m1::Tema1::Update(float)
{
    int width, height;
    glfwGetFramebufferSize(glfwGetCurrentContext(), &width, &height);
    if (width <= 0 || height <= 0)
        return;

    glViewport(0, 0, width, height);
    ClearScreen(glm::vec3(0.08f, 0.10f, 0.15f));

    // Centrez spatiul logic fara sa-l deformez
    const float scale = std::min(width / logicWidth, height / logicHeight);
    const float offsetX = (width - logicWidth * scale) / 2.0f;
    const float offsetY = (height - logicHeight * scale) / 2.0f;
    const glm::mat3 viewport = Translate(offsetX, offsetY) * Scale(scale, scale);
    const glm::mat3 model = Translate(9.0f, 5.0f) * Rotate(glm::radians(20.0f)) * Scale(5.5f, 2.5f);
    const glm::mat3 transform = viewport * model;

    const glm::mat4 modelInPixels(
        glm::vec4(transform[0].x, transform[0].y, 0, 0),
        glm::vec4(transform[1].x, transform[1].y, 0, 0),
        glm::vec4(0, 0, 1, 0),
        glm::vec4(transform[2].x, transform[2].y, 0, 1));
    const glm::mat4 view(1.0f);
    const glm::mat4 projection = glm::ortho(0.0f, float(width), 0.0f, float(height));

    Shader* shader = shaders.at("VertexColor");
    shader->Use();
    glUniformMatrix4fv(shader->loc_model_matrix, 1, GL_FALSE, glm::value_ptr(modelInPixels));
    glUniformMatrix4fv(shader->loc_view_matrix, 1, GL_FALSE, glm::value_ptr(view));
    glUniformMatrix4fv(shader->loc_projection_matrix, 1, GL_FALSE, glm::value_ptr(projection));
    meshes.at("tema1_rectangle")->Render();
}
