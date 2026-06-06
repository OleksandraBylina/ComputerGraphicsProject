//
// Created by Олександра Биліна on 26.05.2026.
//

#ifndef COMPUTERGRAPHICSCPP_MESH_H
#define COMPUTERGRAPHICSCPP_MESH_H

#include <glad/glad.h>
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>

#include <iostream>
#include <vector>
#include <string>

#include "Vertex.h"
#include "Material.h"
#include "/Users/oleksandrabylina/Documents/University/ComputerGraphics/Project/src/graphics/Shader.h"

class Mesh {
    public:
        std::vector<Vertex> vertices; // every point has position, texture coordinate and normal
        std::vector<unsigned int> indices; // how do we build faces of vertices above (from faces)
        glm::mat4 local_transform; //from user's mind :)
        Material material;
        GLuint texture_id;
        bool has_texture;
        void draw(Shader& shader, const glm::mat4& parent_transform) const;
        void get_texture_id(const std::string& path);

        Mesh(const std::vector<Vertex>& vertices,
             const std::vector<unsigned int>& indices); //TODO: constructor with buffers


    private:
        unsigned int material_index;
        GLuint VAO=0; //uns int because it is just ID of OpenGL objects
        GLuint VBO;
        GLuint EBO;
        void make_buffers();


};




#endif //COMPUTERGRAPHICSCPP_MESH_H