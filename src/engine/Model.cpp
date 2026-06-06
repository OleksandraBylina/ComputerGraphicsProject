//
// Created by Олександра Биліна on 26.05.2026.
//

#include "Model.h"
Model::Model(const std::string& path) {
    this->path = path;
    transform = glm::mat4(1.0f); // this shit has no stable default constructor :(
    load_model(path);
}

void Model::load_model(const std::string &path) {
    Assimp::Importer importer;
    const aiScene* scene = importer.ReadFile(path, aiProcess_Triangulate | aiProcess_GenNormals | aiProcess_JoinIdenticalVertices);
    if (!scene || scene->mFlags & AI_SCENE_FLAGS_INCOMPLETE || !scene->mRootNode)
    {
        std::cout << "Assimp error: " << importer.GetErrorString() << std::endl;
        return;
    }
    std::cout << "Scene loaded" << std::endl;
    std::cout << "Meshes: " << scene->mNumMeshes << std::endl;
    std::cout << "Materials: " << scene->mNumMaterials << std::endl;
    std::cout << "Textures: " << scene->mNumTextures << std::endl;
    for (unsigned int i = 0; i < scene->mNumMeshes; i++) {
        meshes.push_back(process_mesh(scene->mMeshes[i]));
    }
    root_node = process_node(scene->mRootNode);

}

std::vector<Vertex> Model::make_vertices_mesh(const aiMesh* mesh) {
    std::vector<Vertex> vertices;
    for (int i = 0; i < mesh->mNumVertices; i++) {
        Vertex vertex;
        vertex.position = glm::vec3(mesh->mVertices[i].x, mesh->mVertices[i].y, mesh->mVertices[i].z);
        if (mesh->mTextureCoords[0]) {
            vertex.tex_coords = glm::vec2(mesh->mTextureCoords[0][i].x, mesh->mTextureCoords[0][i].y);
        }
        else {
            vertex.tex_coords = glm::vec2(0.0f, 0.0f);
        }
        if (mesh->HasNormals()) {
            vertex.normal = glm::vec3(mesh->mNormals[i].x, mesh->mNormals[i].y, mesh->mNormals[i].z);
        }
        else {
            vertex.normal = glm::vec3(0.0f, 1.0f, 0.0f);
        }
        vertices.push_back(vertex);
    }
    return vertices;
}

std::vector<unsigned int> Model::make_indices_mesh(const aiMesh* mesh) {
    std::vector<unsigned int> indices;
    for (int i = 0; i < mesh->mNumFaces; i++) {
        for (int j = 0; j < 3; j++) {
            indices.push_back(mesh->mFaces[i].mIndices[j]);
        }
    }
    return indices;
}

std::string Model::make_name_node(const aiNode* node) {
    return node->mName.C_Str();
}

std::vector<unsigned int> Model::make_indices_node(const aiNode* node) {
    std::vector<unsigned int> indices;
    for (int i = 0; i < node->mNumMeshes; i++) {
        indices.push_back(node->mMeshes[i]);
    }
    return indices;
}

std::vector<ModelNode> Model::make_children_node(const aiNode* node) {
    std::vector<ModelNode> children;
    for (int i = 0; i < node->mNumChildren; i++) {
        children.push_back(process_node(node->mChildren[i]));
    }
    return children;
}

ModelNode Model::process_node(const aiNode* node) {
    ModelNode model_node;
    model_node.name = make_name_node(node);
    model_node.mesh_indices = make_indices_node(node);
    model_node.children = make_children_node(node);
    return model_node;
}


Mesh Model::process_mesh(const aiMesh *mesh) {
    std::vector<Vertex> vertices = make_vertices_mesh(mesh);
    std::vector<unsigned int> indices = make_indices_mesh(mesh);
    return Mesh(vertices, indices);

}

void Model::draw(Shader& shader) {
    root_node.draw(meshes, transform, shader);
}

