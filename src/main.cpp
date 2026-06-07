//
// Created by Олександра Биліна on 26.05.2026.
#include <glad/glad.h>
#include <GLFW/glfw3.h>

#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>

#include <iostream>

#include "/Users/oleksandrabylina/Documents/University/ComputerGraphics/Project/src/graphics/Shader.h"
#include "/Users/oleksandrabylina/Documents/University/ComputerGraphics/Project/src/engine/Model.h"
#include "/Users/oleksandrabylina/Documents/University/ComputerGraphics/Project/src/engine/Camera.h"

const unsigned int WIDTH = 800;
const unsigned int HEIGHT = 600;

Camera camera(
    glm::vec3(0.0f, 1.5f, 8.0f),
    glm::vec3(0.0f, 0.0f, -1.0f),
    glm::vec3(0.0f, 1.0f, 0.0f)
);

float delta_time = 0.0f;
float last_frame = 0.0f;

bool first_mouse = true;
float last_x = WIDTH / 2.0f;
float last_y = HEIGHT / 2.0f;

void framebuffer_size_callback(GLFWwindow* window, int width, int height)
{
    glViewport(0, 0, width, height);
}

void process_input(GLFWwindow* window)
{
    if (glfwGetKey(window, GLFW_KEY_ESCAPE) == GLFW_PRESS) {
        glfwSetWindowShouldClose(window, true);
    }

    if (glfwGetKey(window, GLFW_KEY_W) == GLFW_PRESS) {
        camera.process_keyboard(FORWARD, delta_time);
    }

    if (glfwGetKey(window, GLFW_KEY_S) == GLFW_PRESS) {
        camera.process_keyboard(BACKWARD, delta_time);
    }

    if (glfwGetKey(window, GLFW_KEY_A) == GLFW_PRESS) {
        camera.process_keyboard(LEFT, delta_time);
    }

    if (glfwGetKey(window, GLFW_KEY_D) == GLFW_PRESS) {
        camera.process_keyboard(RIGHT, delta_time);
    }
}

void mouse_callback(GLFWwindow* window, double xpos, double ypos)
{
    if (first_mouse) {
        last_x = xpos;
        last_y = ypos;
        first_mouse = false;
    }

    float xoffset = xpos - last_x;
    float yoffset = last_y - ypos;

    last_x = xpos;
    last_y = ypos;

    camera.process_mouse_movement(xoffset, yoffset);
}

int main()
{
    if (!glfwInit()) {
        std::cout << "Failed to initialize GLFW" << std::endl;
        return -1;
    }

    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);

#ifdef __APPLE__
    glfwWindowHint(GLFW_OPENGL_FORWARD_COMPAT, GL_TRUE);
#endif

    GLFWwindow* window = glfwCreateWindow(WIDTH, HEIGHT, "OpenGL Model Viewer", nullptr, nullptr);

    if (!window) {
        std::cout << "Failed to create GLFW window" << std::endl;
        glfwTerminate();
        return -1;
    }

    glfwMakeContextCurrent(window);
    glfwSetFramebufferSizeCallback(window, framebuffer_size_callback);
    glfwSetCursorPosCallback(window, mouse_callback);
    glfwSetInputMode(window, GLFW_CURSOR, GLFW_CURSOR_DISABLED);

    if (!gladLoadGLLoader((GLADloadproc)glfwGetProcAddress)) {
        std::cout << "Failed to initialize GLAD" << std::endl;
        return -1;
    }

    glEnable(GL_DEPTH_TEST);
    glEnable(GL_CULL_FACE);
    glCullFace(GL_BACK);
    glFrontFace(GL_CCW);

    Shader shader("/Users/oleksandrabylina/Documents/University/ComputerGraphics/Project/src/shaders/model.vert", "/Users/oleksandrabylina/Documents/University/ComputerGraphics/Project/src/shaders/model.frag");

    Model model("/Users/oleksandrabylina/Documents/University/ComputerGraphics/Project/src/models/spider.obj");

    model.transform = glm::mat4(1.0f);
    model.transform = glm::rotate(model.transform, glm::radians(-90.0f), glm::vec3(1.0f, 0.0f, 0.0f));
    model.transform = glm::scale(model.transform, glm::vec3(0.015f));

    std::string texture_path = "/Users/oleksandrabylina/Documents/University/ComputerGraphics/Project/src/textures/garlic.jpeg";


    const bool USE_TEXTURE = false;

    for (int i = 0; i < model.meshes.size(); i++) {
        if (USE_TEXTURE) {
            model.meshes[i].get_texture_id("/Users/oleksandrabylina/Documents/University/ComputerGraphics/Project/src/textures/garlic.jpeg");

            model.meshes[i].material.ambient_color = glm::vec3(0.25f, 0.25f, 0.25f);
            model.meshes[i].material.diffuse_color = glm::vec3(0.8f, 0.75f, 0.7f);
            model.meshes[i].material.specular_color = glm::vec3(0.6f, 0.6f, 0.6f);
            model.meshes[i].material.shininess = 64.0f;
        }
        else {
            model.meshes[i].has_texture = false;
            model.meshes[i].texture_id = 0;

            model.meshes[i].material.ambient_color = glm::vec3(0.2125f, 0.1275f, 0.054f);
            model.meshes[i].material.diffuse_color = glm::vec3(0.714f, 0.4284f, 0.18144f);
            model.meshes[i].material.specular_color = glm::vec3(0.393548f, 0.271906f, 0.166721f);
            model.meshes[i].material.shininess = 25.6f;

        }
    }
    // bronze
    // ambient_color = glm::vec3(0.2125f, 0.1275f, 0.054f);
    // diffuse_color = glm::vec3(0.714f, 0.4284f, 0.18144f);
    // specular_color = glm::vec3(0.393548f, 0.271906f, 0.166721f);
    // shininess = 25.6f;

    // gold
    // ambient_color = glm::vec3(0.24725f, 0.1995f, 0.0745f);
    // diffuse_color = glm::vec3(0.75164f, 0.60648f, 0.22648f);
    // specular_color = glm::vec3(0.628281f, 0.555802f, 0.366065f);
    // shininess = 51.2f;

    // glossy plastic
    // ambient_color = glm::vec3(0.2f, 0.2f, 0.2f);
    // diffuse_color = glm::vec3(0.75f, 0.75f, 0.8f);
    // specular_color = glm::vec3(0.7f, 0.7f, 0.7f);
    // shininess = 64.0f;


    while (!glfwWindowShouldClose(window)) {
        float current_frame = glfwGetTime();
        delta_time = current_frame - last_frame;
        last_frame = current_frame;

        process_input(window);

        glClearColor(0.2f, 0.2f, 0.23f, 1.0f);
        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

        shader.use();

        glm::mat4 view = camera.get_view_matrix();

        glm::mat4 projection = glm::perspective(
            glm::radians(45.0f),
            (float)WIDTH / (float)HEIGHT,
            0.1f,
            100.0f
        );

        shader.set_mat4("view", view);
        shader.set_mat4("projection", projection);

        shader.set_vec3("viewPos", camera.position);

        shader.set_vec3("light.position", glm::vec3(0.0f, 4.0f, 5.0f));
        shader.set_vec3("light.ambient", glm::vec3(0.35f, 0.35f, 0.35f));
        shader.set_vec3("light.diffuse", glm::vec3(0.7f, 0.7f, 0.7f));
        shader.set_vec3("light.specular", glm::vec3(0.8f, 0.8f, 0.8f));

        shader.set_float("light.constant", 1.0f);
        shader.set_float("light.linear", 0.045f);
        shader.set_float("light.quadratic", 0.0075f);

        model.draw(shader);

        glfwSwapBuffers(window);
        glfwPollEvents();
    }

    glfwTerminate();

    return 0;
}