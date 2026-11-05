#include "lab_m1/lab4/lab4.h"

#include <vector>
#include <string>
#include <iostream>

#include "lab_m1/lab4/transform3D.h"

using namespace std;
using namespace m1;


/*
 *  To find out more about `FrameStart`, `Update`, `FrameEnd`
 *  and the order in which they are called, see `world.cpp`.
 */


Lab4::Lab4()
{
}


Lab4::~Lab4()
{
}


void Lab4::Init()
{
    polygonMode = GL_FILL;

    Mesh* mesh = new Mesh("box");
    mesh->LoadMesh(PATH_JOIN(window->props.selfDir, RESOURCE_PATH::MODELS, "primitives"), "box.obj");
    meshes[mesh->GetMeshID()] = mesh;

    Mesh* sphere = new Mesh("sphere");
    sphere->LoadMesh(PATH_JOIN(window->props.selfDir, RESOURCE_PATH::MODELS, "primitives"), "sphere.obj");
    meshes[sphere->GetMeshID()] = sphere;

    // Initialize tx, ty and tz (the translation steps)
    translateX = 0;
    translateY = 0;
    translateZ = 0;

    // Initialize sx, sy and sz (the scale factors)
    scaleX = 1;
    scaleY = 1;
    scaleZ = 1;

    // Initialize angular steps
    angularStepOX = 0;
    angularStepOY = 0;
    angularStepOZ = 0;

    // Sets the resolution of the small viewport
    glm::ivec2 resolution = window->GetResolution();
    miniViewportArea = ViewportArea(50, 50, resolution.x / 5.f, resolution.y / 5.f);

    sunTranslateX = 0;
    sunMoveRight = true;
    earthAngle = 0;
    moonAngle = 0;
}

void Lab4::FrameStart()
{
    // Clears the color buffer (using the previously set color) and depth buffer
    glClearColor(0, 0, 0, 1);
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
}

void Lab4::RenderScene() {
    modelMatrix = glm::mat4(1);
    modelMatrix *= transform3D::Translate(-2.5f, 0.5f, -1.5f);
    modelMatrix *= transform3D::Translate(translateX, translateY, translateZ);
    RenderMesh(meshes["box"], shaders["VertexNormal"], modelMatrix);

    modelMatrix = glm::mat4(1);
    modelMatrix *= transform3D::Translate(0.0f, 0.5f, -1.5f);
    modelMatrix *= transform3D::Scale(scaleX, scaleY, scaleZ);
    RenderMesh(meshes["box"], shaders["Simple"], modelMatrix);

    modelMatrix = glm::mat4(1);
    modelMatrix *= transform3D::Translate(2.5f, 0.5f, -1.5f);
    modelMatrix *= transform3D::RotateOX(angularStepOX);
    modelMatrix *= transform3D::RotateOY(angularStepOY);
    modelMatrix *= transform3D::RotateOZ(angularStepOZ);
    RenderMesh(meshes["box"], shaders["VertexNormal"], modelMatrix);

    // Soarele
    modelMatrix = glm::mat4(1);
    modelMatrix *= transform3D::Translate(sunTranslateX, 2.0f, -4.0f);
    modelMatrix *= transform3D::Scale(0.8f, 0.8f, 0.8f);
    RenderMesh(meshes["sphere"], shaders["VertexNormal"], modelMatrix);

    // Pamantul se roteste in jurul soarelui care se translateaza
    modelMatrix = glm::mat4(1);
    modelMatrix *= transform3D::Translate(sunTranslateX, 2.0f, -4.0f);
    modelMatrix *= transform3D::RotateOY(earthAngle);
    modelMatrix *= transform3D::Translate(sunTranslateX, 2.0f, 4.0f);
    modelMatrix *= transform3D::Scale(0.8f, 0.8f, 0.8f);
    RenderMesh(meshes["sphere"], shaders["VertexNormal"], modelMatrix);

    // Luna se roteste in jurul pamantului care se roteste in jurul soarelui care translateaza
    modelMatrix = glm::mat4(1);
    modelMatrix *= transform3D::Translate(sunTranslateX, 2.0f, -4.0f);
    modelMatrix *= transform3D::RotateOY(earthAngle); // Rotesc sistemu luna-pamant in juurl soarelui
    modelMatrix *= transform3D::Translate(2.0f, 0, 0);
    modelMatrix *= transform3D::RotateOY(moonAngle); // Lunase re roteste in juurl pamantului
    modelMatrix *= transform3D::Translate(0.8f, 0, 0); // Mai departe de pamant pe X
    modelMatrix *= transform3D::Scale(0.2f, 0.2f, 0.2f);
    RenderMesh(meshes["sphere"], shaders["VertexNormal"], modelMatrix);
}

void Lab4::Update(float deltaTimeSeconds)
{
    glLineWidth(3);
    glPointSize(5);
    glPolygonMode(GL_FRONT_AND_BACK, polygonMode);

    float sunSpeed = 1.0f;
    float earthSpeed = 1.0f;
    float moonSpeed = 1.0f;

    // Soarele translateaza st-dr pana la o limita
    if (sunMoveRight) {
        sunTranslateX += sunSpeed * deltaTimeSeconds;

        if (sunTranslateX >= 3.0f) {
            sunMoveRight = false;
        }
    }
    else {
        sunTranslateX -= sunSpeed * deltaTimeSeconds;

        if (sunTranslateX <= -3.0f) {
            sunMoveRight = true;
        }
    }

    // Pamantul orbiteaza
    earthAngle += earthSpeed * deltaTimeSeconds;

    // Luna orbiteaza
    moonAngle += moonSpeed * deltaTimeSeconds;

    // Sets the screen area where to draw
    glm::ivec2 resolution = window->GetResolution();
    glViewport(0, 0, resolution.x, resolution.y);

    RenderScene();
    DrawCoordinateSystem();

    glClear(GL_DEPTH_BUFFER_BIT);
    glViewport(miniViewportArea.x, miniViewportArea.y, miniViewportArea.width, miniViewportArea.height);

    // TODO(student): render the scene again, in the new viewport
    RenderScene();

    DrawCoordinateSystem();
}

void Lab4::FrameEnd()
{
}


/*
 *  These are callback functions. To find more about callbacks and
 *  how they behave, see `input_controller.h`.
 */


void Lab4::OnInputUpdate(float deltaTime, int mods)
{
    // TODO(student): Add transformation logic
    float moveSpeed = 1.0f;
    float scaleSpeed = 1.0f;
    float rotateSpeed = 1.0f;

    // Translatia WASDRF
    if (window->KeyHold(GLFW_KEY_W)) {
        translateZ -= moveSpeed * deltaTime;
    }

    if (window->KeyHold(GLFW_KEY_S)) {
        translateZ += moveSpeed * deltaTime;
    }

    if (window->KeyHold(GLFW_KEY_A)) {
        translateX -= moveSpeed * deltaTime;
    }

    if (window->KeyHold(GLFW_KEY_D)) {
        translateX += moveSpeed * deltaTime;
    }

    if (window->KeyHold(GLFW_KEY_F)) {
        translateY -= moveSpeed * deltaTime;
    }

    if (window->KeyHold(GLFW_KEY_R)) {
        translateY += moveSpeed * deltaTime;
    }

    // Scalare fata de centrul propriu 12
    if (window->KeyHold(GLFW_KEY_1)) {
        scaleX += scaleSpeed * deltaTime;
        scaleY += scaleSpeed * deltaTime;
        scaleZ += scaleSpeed * deltaTime;
    }

    if (window->KeyHold(GLFW_KEY_2)) {
        scaleX -= scaleSpeed * deltaTime;
        scaleY -= scaleSpeed * deltaTime;
        scaleZ -= scaleSpeed * deltaTime;
    }

    // Rotatie in jurul axelor OX, OY, OZ
    if (window->KeyHold(GLFW_KEY_3)) {
        angularStepOX += rotateSpeed * deltaTime;
    }

    if (window->KeyHold(GLFW_KEY_4)) {
        angularStepOX -= rotateSpeed * deltaTime;
    }

    if (window->KeyHold(GLFW_KEY_5)) {
        angularStepOY += rotateSpeed * deltaTime;
    }

    if (window->KeyHold(GLFW_KEY_6)) {
        angularStepOY -= rotateSpeed * deltaTime;
    }

    if (window->KeyHold(GLFW_KEY_7)) {
        angularStepOZ += rotateSpeed * deltaTime;
    }

    if (window->KeyHold(GLFW_KEY_8)) {
        angularStepOZ -= rotateSpeed * deltaTime;
    }
}


void Lab4::OnKeyPress(int key, int mods)
{
    // Add key press event
    if (key == GLFW_KEY_SPACE)
    {
        switch (polygonMode)
        {
        case GL_POINT:
            polygonMode = GL_FILL;
            break;
        case GL_LINE:
            polygonMode = GL_POINT;
            break;
        default:
            polygonMode = GL_LINE;
            break;
        }
    }
    
    // TODO(student): Add viewport movement and scaling logic
    int step = 5;
    
    // Deplasarea viewport-ului mic IJKL
    if (key == GLFW_KEY_I) {
        miniViewportArea.y += step;
    }

    if (key == GLFW_KEY_K) {
        miniViewportArea.y -= step;
    }

    if (key == GLFW_KEY_L) {
        miniViewportArea.x += step;
    }

    if (key == GLFW_KEY_J) {
        miniViewportArea.x -= step;
    }

    // a / b = 16 / 9
    // b = 9a / 16
    int a = 16;
    int b = a * 9 / 16;

    // Redimensionare viewport UO
    if (key == GLFW_KEY_U) {
        miniViewportArea.width -= a;
        miniViewportArea.height -= b;
    }

    if (key == GLFW_KEY_O) {
        miniViewportArea.width += a;
        miniViewportArea.height += b;
    }
}


void Lab4::OnKeyRelease(int key, int mods)
{
    // Add key release event
}


void Lab4::OnMouseMove(int mouseX, int mouseY, int deltaX, int deltaY)
{
    // Add mouse move event
}


void Lab4::OnMouseBtnPress(int mouseX, int mouseY, int button, int mods)
{
    // Add mouse button press event
}


void Lab4::OnMouseBtnRelease(int mouseX, int mouseY, int button, int mods)
{
    // Add mouse button release event
}


void Lab4::OnMouseScroll(int mouseX, int mouseY, int offsetX, int offsetY)
{
}


void Lab4::OnWindowResize(int width, int height)
{
}
