//
// Created by Олександра Биліна on 26.05.2026.
#include <glad/glad.h>
#include <GLFW/glfw3.h>

#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>

#include <iostream>

#include "/Users/oleksandrabylina/Documents/University/ComputerGraphics/Project/src/graphics/Shader.h"
#include "/Users/oleksandrabylina/Documents/University/ComputerGraphics/Project/src/engine/Model.h"

const unsigned int WIDTH = 800;
const unsigned int HEIGHT = 600;

void framebuffer_size_callback(GLFWwindow* window, int width, int height)
{
    glViewport(0, 0, width, height);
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

    for (int i = 0; i < model.meshes.size(); i++) {
        model.meshes[i].get_texture_id("/Users/oleksandrabylina/Documents/University/ComputerGraphics/Project/src/textures/garlic.jpeg");
    }

    while (!glfwWindowShouldClose(window)) {
        if (glfwGetKey(window, GLFW_KEY_ESCAPE) == GLFW_PRESS) {
            glfwSetWindowShouldClose(window, true);
        }

        glClearColor(0.2f, 0.2f, 0.23f, 1.0f);
        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

        shader.use();

        glm::vec3 camera_position = glm::vec3(0.0f, 1.5f, 8.0f);

        glm::mat4 view = glm::lookAt(
            camera_position,
            glm::vec3(0.0f, 0.0f, 0.0f),
            glm::vec3(0.0f, 1.0f, 0.0f)
        );

        glm::mat4 projection = glm::perspective(
            glm::radians(45.0f),
            (float)WIDTH / (float)HEIGHT,
            0.1f,
            100.0f
        );

        shader.set_mat4("view", view);
        shader.set_mat4("projection", projection);

        shader.set_vec3("viewPos", camera_position);

        shader.set_vec3("light.position", glm::vec3(0.0f, 4.0f, 5.0f));
        shader.set_vec3("light.ambient", glm::vec3(0.35f, 0.35f, 0.35f));
        shader.set_vec3("light.diffuse", glm::vec3(0.7f, 0.7f, 0.7f));
        shader.set_vec3("light.specular", glm::vec3(0.2f, 0.2f, 0.2f));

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