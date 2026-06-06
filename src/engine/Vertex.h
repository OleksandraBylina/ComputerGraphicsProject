//
// Created by Олександра Биліна on 26.05.2026.
//

#ifndef COMPUTERGRAPHICSCPP_VERTEX_H
#define COMPUTERGRAPHICSCPP_VERTEX_H

#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <iostream>

struct Vertex {
    glm::vec3 position;
    glm::vec2 tex_coords;
    glm::vec3 normal;
};

#endif //COMPUTERGRAPHICSCPP_VERTEX_H