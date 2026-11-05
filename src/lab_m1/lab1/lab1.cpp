#include "lab_m1/lab1/lab1.h"

#include <vector>
#include <iostream>

using namespace std;
using namespace m1;


/*
 *  To find out more about `FrameStart`, `Update`, `FrameEnd`
 *  and the order in which they are called, see `world.cpp`.
 */


Lab1::Lab1()
{
    // TODO(student): Never forget to initialize class variables!
    red = 0.0f;
    green = 0.0f;
    blue = 0.0f;
    mesh_index = 0;
    position = glm::vec3(2, 0.5f, 0); // pozitia elem ciclat
    isJump = false;
    jumpX = 0.0f;
    startX = 0.0f;
    startY = 0.0f;
}


Lab1::~Lab1()
{
}


void Lab1::Init()
{
    // Load a mesh from file into GPU memory. We only need to do it once,
    // no matter how many times we want to draw this mesh.
    {
        Mesh* mesh = new Mesh("box");
        mesh->LoadMesh(PATH_JOIN(window->props.selfDir, RESOURCE_PATH::MODELS, "primitives"), "box.obj");
        meshes[mesh->GetMeshID()] = mesh;
    }

    // TODO(student): Load some more meshes. The value of RESOURCE_PATH::MODELS
    // is actually a path on disk, go there and you will find more meshes.
    {
        Mesh* mesh = new Mesh("teapot");
        mesh->LoadMesh(PATH_JOIN(window->props.selfDir, RESOURCE_PATH::MODELS, "primitives"), "teapot.obj");
        meshes[mesh->GetMeshID()] = mesh;
    }

    {
        Mesh* mesh = new Mesh("sphere");
        mesh->LoadMesh(PATH_JOIN(window->props.selfDir, RESOURCE_PATH::MODELS, "primitives"), "sphere.obj");
        meshes[mesh->GetMeshID()] = mesh;
    }
}


void Lab1::FrameStart()
{
}


void Lab1::Update(float deltaTimeSeconds)
{
    glm::ivec2 resolution = window->props.resolution;

    // Sets the clear color for the color buffer

    // TODO(student): Generalize the arguments of `glClearColor`.
    // You can, for example, declare three variables in the class header,
    // that will store the color components (red, green, blue).
    glClearColor(red, green, blue, 1);

    // Clears the color buffer (using the previously set color) and depth buffer
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

    // Sets the screen area where to draw
    glViewport(0, 0, resolution.x, resolution.y);

    // Render the object
    RenderMesh(meshes["box"], glm::vec3(1, 0.5f, 0), glm::vec3(0.5f));

    // Render the object again but with different properties
    RenderMesh(meshes["box"], glm::vec3(-1, 0.5f, 0));

    // TODO(student): We need to render (a.k.a. draw) the mesh that
    // was previously loaded. We do this using `RenderMesh`. Check the
    // signature of this function to see the meaning of its parameters.
    // You can draw the same mesh any number of times.
    // RenderMesh(meshes["teapot"], glm::vec3(2, 0.5f, 0), glm::vec3(0.5f));

    // Un singur obiect care isi schimba geometria in functie de idx
    if (mesh_index == 0) {
        RenderMesh(meshes["box"], position, glm::vec3(0.5f));
    }
    else if (mesh_index == 1) {
        RenderMesh(meshes["teapot"], position, glm::vec3(0.5f));
    }
    else if (mesh_index == 2) {
        RenderMesh(meshes["sphere"], position, glm::vec3(0.5f));
    }

    // Bonus: y = ax^2 + bx + c
    // Pt parabola cu varful in sus, a < 0
    // Fie a = -1 si b = 2 --> y = -x^2 + 2x
    // Saritura incepe la jumpX = 0 si se termina la jumpX = 2, iar varful este la jumpX = jumpY = 1
    if (isJump) {
        float speed = 1.0f; // Ca in OnInputUpdate
        jumpX = jumpX + speed * deltaTimeSeconds; // deplasare = viteza * timp
        
        // y = -x^2 + 2x
        float jumpY = -jumpX * jumpX + 2.0f * jumpX;

        position.x = startX + jumpX;
        position.y = startY + jumpY;

        if (jumpX >= 2.0f) {
            position.x = startX + 2.0f;
            position.y = startY;

            isJump = false;
            jumpX = 0.0f;
        }
    }
}


void Lab1::FrameEnd()
{
    DrawCoordinateSystem();
}


/*
 *  These are callback functions. To find more about callbacks and
 *  how they behave, see `input_controller.h`.
 */


void Lab1::OnInputUpdate(float deltaTime, int mods)
{
    // Treat continuous update based on input

    // TODO(student): Add some key hold events that will let you move
    // a mesh instance on all three axes. You will also need to
    // generalize the position used by `RenderMesh`.

    // speed = unitati / secunda;
    float speed = 1.0f; // ceva default

    // OZ --> inainte / inapoi
    if (window->KeyHold(GLFW_KEY_W)) {
        // position.z -= 0.1f; ---> Miscarea ar depinde de fps, iar la un monitor mai rapid, obiectul s ar misca mai repede
        position.z -= speed * deltaTime; // Cat ma deplasez in frame ul actual
    }
    if (window->KeyHold(GLFW_KEY_S)) {
        position.z += speed * deltaTime;
    }

    // OX --> st / dr
    if (window->KeyHold(GLFW_KEY_A)) {
        position.x -= speed * deltaTime;
    }
    if (window->KeyHold(GLFW_KEY_D)) {
        position.x += speed * deltaTime;
    }

    // OY --> sus / jos
    if (window->KeyHold(GLFW_KEY_E)) {
        position.y += speed * deltaTime;
    }
    if (window->KeyHold(GLFW_KEY_Q)) {
        position.y -= speed * deltaTime;
    }
}


void Lab1::OnKeyPress(int key, int mods)
{
    // Add key press event
    if (key == GLFW_KEY_F) {
        // TODO(student): Change the values of the color components.
        red = 0.6f;
        green = 0.7f;
        blue = 0.8f;
    }

    // TODO(student): Add a key press event that will let you cycle
    // through at least two meshes, rendered at the same position.
    // You will also need to generalize the mesh name used by `RenderMesh`.
    if (key == GLFW_KEY_R) {
        mesh_index++;
        if (mesh_index > 2) {
            mesh_index = 0;
        }
    }

    // Bonus:
    if (key == GLFW_KEY_SPACE && !isJump) {
        isJump = true;
        jumpX = 0.0f;
        startX = position.x;
        startY = position.y;
    }
}


void Lab1::OnKeyRelease(int key, int mods)
{
    // Add key release event
}


void Lab1::OnMouseMove(int mouseX, int mouseY, int deltaX, int deltaY)
{
    // Add mouse move event
}


void Lab1::OnMouseBtnPress(int mouseX, int mouseY, int button, int mods)
{
    // Add mouse button press event
}


void Lab1::OnMouseBtnRelease(int mouseX, int mouseY, int button, int mods)
{
    // Add mouse button release event
}


void Lab1::OnMouseScroll(int mouseX, int mouseY, int offsetX, int offsetY)
{
    // Treat mouse scroll event
}


void Lab1::OnWindowResize(int width, int height)
{
    // Treat window resize event
}
