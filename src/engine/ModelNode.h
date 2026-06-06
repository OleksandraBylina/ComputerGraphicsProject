#ifndef COMPUTERGRAPHICSCPP_MODELNODE_H
#define COMPUTERGRAPHICSCPP_MODELNODE_H

#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>

#include <iostream>
#include <vector>
#include <string>

#include "/Users/oleksandrabylina/Documents/University/ComputerGraphics/Project/src/graphics/Shader.h"

class Mesh;

class ModelNode {
public:
    std::string name;
    glm::mat4 transform;
    std::vector<unsigned int> mesh_indices;
    std::vector<ModelNode> children;

    ModelNode();

    void draw(const std::vector<Mesh>& meshes, const glm::mat4& parent_transform, Shader& shader);
};

#endif //COMPUTERGRAPHICSCPP_MODELNODE_H