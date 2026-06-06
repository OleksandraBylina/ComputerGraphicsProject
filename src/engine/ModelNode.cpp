#include "ModelNode.h"
#include "Mesh.h"
#include "/Users/oleksandrabylina/Documents/University/ComputerGraphics/Project/src/graphics/Shader.h"

ModelNode::ModelNode() {
    name = ""; // we don't need geometry here so let's leave it empty
    transform = glm::mat4(1.0f);
}

void ModelNode::draw(const std::vector<Mesh>& meshes, const glm::mat4& parent_transform, Shader& shader) {
    for (int i = 0; i < mesh_indices.size(); i++) {
        const Mesh& mesh = meshes[mesh_indices[i]];
        mesh.draw(shader, parent_transform * transform);
    }
    for (int i = 0; i < children.size(); i++) {
        children[i].draw(meshes, parent_transform * transform, shader);
    }
}


