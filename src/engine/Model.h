//
// Created by Олександра Биліна on 26.05.2026.
//

#ifndef COMPUTERGRAPHICSCPP_MODEL_H
#define COMPUTERGRAPHICSCPP_MODEL_H

#include <assimp/scene.h>
#include <assimp/Importer.hpp>
#include <assimp/postprocess.h>

#include <glm/glm.hpp>

#include <string>
#include <vector>

#include "Mesh.h"
#include "ModelNode.h"
#include "Material.h"
#include "/Users/oleksandrabylina/Documents/University/ComputerGraphics/Project/src/graphics/Shader.h"

class Model {
public:
    ModelNode root_node;
    std::vector<Mesh> meshes;
    std::string path;
    glm::mat4 transform;
    Model(const std::string& path);
    void draw(Shader& shader);
private:
    void load_model(const std::string& path);

    std::vector<Vertex> make_vertices_mesh(const aiMesh* mesh);
    std::vector<unsigned int> make_indices_mesh(const aiMesh* mesh);

    std::string make_name_node(const aiNode* node);
    std::vector<unsigned int> make_indices_node(const aiNode* node);
    std::vector<ModelNode> make_children_node(const aiNode* node);

    ModelNode process_node(const aiNode* node);
    Mesh process_mesh(const aiMesh* mesh);
    // std::vector<Mesh> process_meshes(const aiScene* scene); // seems like bullshit idk
    Material process_material(aiMaterial* material, const aiScene* scene);


};



#endif //COMPUTERGRAPHICSCPP_MODEL_H